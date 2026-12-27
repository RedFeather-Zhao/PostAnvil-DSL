/**
 * @file   compiler.hpp
 * @brief  PostAnvil DSL 编译器，基于 ANTLR4 ParseTree 将 DSL 源文本编译为可执行的算子管道
 *
 * @author RedFeather-Zhao
 * @date   July 2026
 * @copyright Copyright (c) 2026 RedFeather-Zhao, All Rights Reserved.
 */

#pragma once

#include <charconv>
#include <memory>
#include <unordered_set>
#include <format>

#include "PostAnvilLexer.h"
#include "PostAnvilParser.h"
#include "PostAnvilBaseListener.h"

#include "compiler_error.hpp"
#include "error_listener.hpp"

#include "program.hpp"
#include "fusion.hpp"
#include "expr_compiler.hpp"
#include "builtins.hpp"
#include "runtime_check.hpp"

namespace postanvil {

// ====================== PostAnvilCompiler =========================

/**
 * @brief PostAnvil DSL 编译器
 * @details 基于 ANTLR4 Listener 模式遍历 ParseTree，将 DSL 源文本编译为 CompiledProgram
 *
 * 编译流程：
 * 1. ANTLR4 词法/语法分析生成 ParseTree
 * 2. Listener 遍历 ParseTree，处理各类规则
 * 3. 表达式部分由 TreeExprCompiler 递归编译生成闭包
 * 4. 最终产出包含算子列表和函数注册表的 CompiledProgram
 *
 * DSL 支持以下规则
 * - FILTER：条件过滤
 * - ATTR：  属性计算
 * - GROUP： 创建新类别
 * - APPEND：追加实例
 * - SORT：  按多关键字原地稳定排序
 * - FUNC：  自定义函数
 * - SELECT：按序选择或动态评分
 * - FUSE：  分组并融合实例
 *
 * 类型系统：
 * - 编译期使用 Type 枚举推导表达式类型
 * - 运行时使用 Val 多态值传递数据
 */
class PostAnvilCompiler : public ::PostAnvilBaseListener {
public:
	PostAnvilCompiler() = default;

	/**
	 * @brief 编译 DSL 源文本
	 * @param source DSL 源代码
	 * @return CompiledProgram 编译结果，包含算子管道和函数表
	 * @throws PACompileError 语法错误或编译错误时抛出
	 */
	CompiledProgram compile(std::string_view source) {
		// 重置编译状态
		m_program = CompiledProgram();
		m_selecting = false;
		m_loop_depth = 0;
		m_dynamic = m_connect = m_reduce = false;
		m_pending.clear();
		m_windows.clear();
		m_states.clear();
		m_next.clear();
		m_current_filter.reset();
		m_current_attr.reset();
		m_current_group.reset();
		m_current_append.reset();
		m_current_sort.reset();
		m_current_vardef.reset();
		m_type_scope.clear();
		register_builtin_functions(m_program.functions);
		m_expr_compiler.set_functions(&m_program.functions);
		m_expr_compiler.set_type_scope(&m_type_scope);

		// 初始化 ANTLR4 组件
		antlr4::ANTLRInputStream input(source);
		::PostAnvilLexer lexer(&input);
		antlr4::CommonTokenStream tokens(&lexer);
		::PostAnvilParser parser(&tokens);

		lexer.removeErrorListeners();
		parser.removeErrorListeners();

		PostAnvilErrorListener error_listener;
		lexer.addErrorListener(&error_listener);
		parser.addErrorListener(&error_listener);

		::PostAnvilParser::ProgramContext* tree = parser.program();

		error_listener.throw_if_error(source);

		// 遍历 ParseTree 构建算子管道
		try {
			antlr4::tree::ParseTreeWalker::DEFAULT.walk(this, tree);
		}
		catch (const PACompileError& error) {
			rethrow_compile_error(source, error);
		}

		return std::move(m_program);
	}

private: // Listener 回调实现

	// HISTORY 采用固定窗口，仅收集显式声明的标量字段。
	static std::size_t window_size(antlr4::Token* token, antlr4::ParserRuleContext* ctx) {
		const auto text = token->getText();
		std::size_t n = 0;
		const auto end = text.data() + text.size();
		auto [ptr, ec] = std::from_chars(text.data(), end, n);
		if (ec != std::errc{} || ptr != end || n == 0) report_semantic_error("Expected a positive integer", ctx);
		return n;
	}

	void memory(StatementFunc run) {
		m_program.needs_session = true;
		m_program.operators.push_back(std::make_unique<MemoryOperator>(std::move(run)));
	}

	void enterStateDef(::PostAnvilParser::StateDefContext* ctx) override {
		const auto name = utils::get_upper_text(ctx->IDENTIFIER());
		check_declaration(name, ctx);
		Val init;
		if (ctx->STRING()) init = utils::strip_quotes(ctx->STRING()->getText());
		else if (ctx->BOOL_LIT()) init = utils::get_upper_text(ctx->BOOL_LIT()) == "TRUE";
		else {
			try { init = (ctx->MINUS() ? -1.0 : 1.0) * std::stod(ctx->NUMBER()->getText()); }
			catch (const std::out_of_range&) { report_semantic_error("Numeric literal out of range", ctx); }
		}
		if (parseType(ctx->type()) != init.type()) report_semantic_error("STATE requires a matching scalar literal", ctx);
		m_type_scope.set_global(name, init.type());
		m_states.emplace(name, init.type());
		memory([name, init](EvaluationContext& ctx) {
			const auto& value = ctx.next->values.try_emplace(name, init).first->second;
			ctx.scene.io_set(name, value);
		});
	}

	void enterNextDef(::PostAnvilParser::NextDefContext* ctx) override {
		const auto name = utils::get_upper_text(ctx->IDENTIFIER());
		if (!m_states.contains(name) || !m_next.insert(name).second) {
			report_semantic_error("NEXT requires a declared STATE and a single update", ctx);
		}
		auto expr = m_expr_compiler.compile(ctx->expr());
		auto type = m_states.at(name);
		if (!type_compatible(expr.type, type)) report_semantic_error("NEXT type mismatch", ctx);
		memory([name, type, f = std::move(expr.func)](EvaluationContext& ctx) {
			auto val = f(ctx);
			detail::require_runtime_type(val, type, "NEXT");
			if (type == Type::T_NUM && !std::isfinite(val.as_num())) throw PARuntimeError("NEXT requires a finite number");
			ctx.next->values.insert_or_assign(name, std::move(val));
		});
	}

	void enterRememberDef(::PostAnvilParser::RememberDefContext* ctx) override {
		const auto name = utils::get_upper_text(ctx->name);
		if (utils::get_upper_text(ctx->keep) != "KEEP" || m_windows.contains(name)) {
			report_semantic_error("Expected REMEMBER with a unique name and KEEP", ctx);
		}
		Window window{window_size(ctx->depth, ctx), {}};
		for (auto* item : ctx->projection()) {
			auto key = utils::get_upper_text(item->IDENTIFIER());
			auto known = attribute_types::instance_property(key);
			auto type = item->type() ? parseType(item->type()) : known;
			if (type == Type::T_INST || type == Type::T_ANY || !type_compatible(known, type)
				|| !window.fields.emplace(key, type).second) {
				report_semantic_error("Expected a unique scalar field, e.g. track_key: STR", item);
			}
		}
		m_windows.emplace(name, window);
		memory([name, window, source = m_expr_compiler.compileClassExpr(ctx->class_expr())](EvaluationContext& ctx) {
			auto frame = std::make_shared<FrameSnapshot>();
			frame->timestamp_us = ctx.timestamp_us;
			auto cls = source(ctx);
			if (ctx.scene.cls_exists(cls)) {
				for (auto id : ctx.scene.cls_insts(cls)) {
					auto handle = ctx.bind_handle({id, cls});
					auto& row = frame->rows.emplace_back();
					for (const auto& [key, type] : window.fields) {
						auto value = ctx.scene.inst_prop(handle, key);
						detail::require_runtime_type(value, type, key);
						if (type == Type::T_NUM && !std::isfinite(value.as_num())) throw PARuntimeError("REMEMBER requires finite numbers");
						row.emplace(key, std::move(value));
					}
				}
			}
			auto& history = ctx.next->history[name];
			history.push_front(std::move(frame));
			if (history.size() > window.depth) history.pop_back();
		});
	}

	// =========================== IMPORT ===========================

	void enterImportDef(::PostAnvilParser::ImportDefContext* ctx) override {
		for (auto* item : ctx->importItem()) {
			std::string hostName = utils::get_upper_text(item->host);
			std::string localName = item->local
				? utils::get_upper_text(item->local)
				: hostName;
			Type type = parseType(item->type());

			check_declaration(localName, item);
			m_type_scope.set_global(localName, type);

			auto op = std::make_unique<ImportOperator>();
			op->host_name = hostName;
			op->local_name = localName;
			op->var_type = type;
			m_program.operators.emplace_back(std::move(op));
		}
	}

	// =========================== EXPORT ===========================

	void enterExportDef(::PostAnvilParser::ExportDefContext* ctx) override {
		for (auto* item : ctx->exportItem()) {
			std::string hostName = item->host->getText();
			auto typed = m_expr_compiler.compile(item->expr());

			auto op = std::make_unique<ExportOperator>();
			op->host_name = hostName;
			op->expression = std::move(typed.func);
			m_program.operators.emplace_back(std::move(op));
		}
	}

	// =========================== GlobalDef ===========================

	/**
	 * @brief 全局变量定义/赋值语句
	 *		globalDef
	 *			: type IDENTIFIER '=' expr NEWLINE
	 *			| IDENTIFIER '=' expr NEWLINE
	 *			;
	 *
	 * @param ctx
	 */
	void enterGlobalDef(::PostAnvilParser::GlobalDefContext* ctx) override {
		auto varName = utils::get_upper_text(ctx->IDENTIFIER());
		if (m_states.contains(varName)) report_semantic_error("Use NEXT to update STATE", ctx);
		auto initExpr = m_expr_compiler.compile(ctx->expr());
		Type type = Type::T_ANY;

		if (ctx->type()) {
			// 若带类型，则为变量声明
			type = parseType(ctx->type());
			if (type_strict_equal(type, Type::T_ANY)) {
				type = initExpr.type;
			}

			if (!type_compatible(initExpr.type, type)) {
				auto err = std::format("Global variable '{}' declared as {} but initialized with {}",
					varName, type_name(type), type_name(initExpr.type));
				report_semantic_error(err, ctx);
			}

			if (m_type_scope.checkup(varName)) {
				auto err = std::format("Global variable '{}' already declared, type = {}",
					varName, type_name(type));
				report_semantic_error(err, ctx);
			}
			m_type_scope.set_global(varName, type);
		}
		else {
			// 否则为赋值，应确保类型一致
			if (!m_type_scope.checkup(varName)) {
				auto err = std::format("Cannot assign to undeclared global variable '{}'", varName);
				report_semantic_error(err, ctx);
			}

			m_type_scope.lookup(varName, type);
			if (!type_compatible(initExpr.type, type)) {
				auto err = std::format("Global variable '{}' declared as {} but assigned with {}",
					varName, type_name(type), type_name(initExpr.type));
				report_semantic_error(err, ctx);
			}
		}

		m_current_vardef = std::make_unique<VarDefOperator>();
		m_current_vardef->var_name = varName;
		m_current_vardef->var_type = type;
		m_current_vardef->initializer = std::move(initExpr.func);
	}

	void exitGlobalDef(::PostAnvilParser::GlobalDefContext* /*ctx*/) override {
		if (m_current_vardef) {
			m_program.operators.emplace_back(std::move(m_current_vardef));
		}
	}

	ValFunc numeric(::PostAnvilParser::ExprContext* ctx) {
		auto expr = m_expr_compiler.compile(ctx);
		if (!type_compatible(expr.type, Type::T_NUM)) report_semantic_error("Expected NUM", ctx);
		return std::move(expr.func);
	}

	void enterFuse_rule(::PostAnvilParser::Fuse_ruleContext* ctx) override {
		auto op = std::make_unique<FuseOperator>();
		op->source = m_expr_compiler.compileClassExpr(ctx->source);
		if (ctx->dest) op->destination = m_expr_compiler.compileClassExpr(ctx->dest);
		op->left = utils::get_upper_text(ctx->left);
		op->right = utils::get_upper_text(ctx->right);
		if (op->left == op->right) report_semantic_error("CONNECT needs distinct names", ctx);
		m_type_scope.push();
		m_type_scope.set_local(op->left, Type::T_INST);
		m_type_scope.set_local(op->right, Type::T_INST);
		m_connect = true;
		for (auto* stmt : ctx->link->statement()) op->link.emplace_back(compileFuncStatement(stmt));
		m_connect = false;
		m_type_scope.pop();

		m_type_scope.push();
		m_reduce = true;
		for (auto* stmt : ctx->reduce->statement()) op->reduce.emplace_back(compileFuncStatement(stmt));
		m_reduce = false;
		m_type_scope.pop();
		m_program.operators.emplace_back(std::move(op));
	}

	StatementFunc compileEmit(::PostAnvilParser::Emit_boxContext* ctx) {
		if (!m_reduce || utils::get_upper_text(ctx->constructor) != "BOX" || ctx->expr().size() != 5) {
			report_semantic_error("Expected EMIT BOX(x, y, w, h, conf) in REDUCE", ctx);
		}
		std::string policy;
		if (ctx->mask) {
			policy = utils::get_upper_text(ctx->policy);
			if (utils::get_upper_text(ctx->mask) != "MASK" || (policy != "NONE" && policy != "UNION")) {
				report_semantic_error("Expected MASK UNION or MASK NONE", ctx);
			}
		}
		std::vector<ValFunc> fields;
		for (auto* expr : ctx->expr()) fields.push_back(numeric(expr));
		return [fields = std::move(fields), policy](EvaluationContext& ctx) {
			double v[5];
			for (std::size_t i = 0; i < 5; ++i) {
				v[i] = fields[i](ctx).as_num();
				if (!std::isfinite(v[i])) throw PARuntimeError("EMIT requires finite values");
			}
			if (v[2] < 0 || v[3] < 0 || v[4] < 0 || v[4] > 1) throw PARuntimeError("Invalid EMIT dimensions or confidence");
			if (policy.empty()) {
				for (auto id : ctx.members) {
					if (ctx.scene.inst_at(id).has_mask()) throw PARuntimeError("Specify MASK UNION or MASK NONE");
				}
			}
			ctx.emitted.emplace(v[0], v[1], v[2], v[3], v[4]);
			ctx.union_mask = policy == "UNION";
			ctx.do_return(true);
		};
	}

	// =========================== SELECT ===========================

	void enterSelect_rule(::PostAnvilParser::Select_ruleContext* ctx) override {
		m_current_kind = RuleKind::SELECT;
		auto op = std::make_unique<SelectOperator>();
		op->target = compileClassSelector(ctx->class_selector());
		op->candidate = utils::get_upper_text(ctx->candidate);
		if (ctx->expr()) {
			op->initial = numeric(ctx->expr());
			op->descending = ctx->direction()->DESC() != nullptr;
			m_dynamic = true;
			if (ctx->dest) {
				if (ctx->class_selector()->class_group() || op->target.class_exprs.size() != 1) {
					report_semantic_error("WRITE requires a single class", ctx);
				}
				op->write = utils::get_upper_text(ctx->dest);
				if (op->write != "CONF" && Instance::is_builtin(op->write)) {
					report_semantic_error("WRITE expects conf or a custom property", ctx);
				}
			}
		}
		m_type_scope.push();
		m_type_scope.set_local(op->candidate, Type::T_INST);
		m_selecting = true;
		for (auto* stmt : ctx->stmt_block()->statement()) {
			op->body.emplace_back(compileFuncStatement(stmt));
		}
		m_dynamic = m_selecting = false;
		m_type_scope.pop();
		m_program.operators.emplace_back(std::move(op));
	}

	// =========================== FILTER ===========================

	void enterFilter_rule(::PostAnvilParser::Filter_ruleContext* ctx) override {
		m_current_kind = RuleKind::FILTER;
		m_current_filter = std::make_unique<FilterOperator>();
		m_current_filter->target = compileClassSelector(ctx->class_selector());
	}

	void exitFilter_rule(::PostAnvilParser::Filter_ruleContext* /*ctx*/) override {
		if (m_current_filter) {
			m_program.operators.emplace_back(std::move(m_current_filter));
		}
	}

	/**
	 * @brief 处理布尔表达式，将其编译为过滤条件
	 * @details FILTER、GROUP、APPEND 规则中的条件行统一由此处处理
	 */
	void enterBool_expr(::PostAnvilParser::Bool_exprContext* ctx) override {
		auto filterFunc = m_expr_compiler.compileAsBool(ctx->or_expr());

		if (m_current_filter) {
			m_current_filter->conditions.emplace_back(filterFunc);
		}
		else if (m_current_group) {
			m_current_group->conditions.emplace_back(filterFunc);
		}
		else if (m_current_append) {
			m_current_append->conditions.emplace_back(filterFunc);
		}
	}

	// ============================ ATTR ============================

	void enterAttr_rule(::PostAnvilParser::Attr_ruleContext* ctx) override {
		m_current_kind = RuleKind::ATTR;
		m_current_attr = std::make_unique<AttributeOperator>();
		m_current_attr->target = compileClassSelector(ctx->class_selector());
	}

	void exitAttr_rule(::PostAnvilParser::Attr_ruleContext* /*ctx*/) override {
		if (m_current_attr) {
			m_program.operators.emplace_back(std::move(m_current_attr));
		}
	}

	/**
	 * @brief 处理属性定义语句
	 * @details 区分实例属性 self.xxx 和类别属性 "cls".xxx
	 */
	void enterAttr_def(::PostAnvilParser::Attr_defContext* ctx) override {
		if (!m_current_attr) {
			return;
		}

		auto* lvalue = ctx->attr_lvalue();
		if (!lvalue) {
			return;
		}

		std::string attr_name;
		bool is_class_attr = false;
		std::string cls_name;

		if (auto* inst_def =
			dynamic_cast<::PostAnvilParser::InstanceAttrDefContext*>(lvalue))
		{
			attr_name = utils::get_upper_text(inst_def->IDENTIFIER());
		}
		else if (auto* cls_def = dynamic_cast<::PostAnvilParser::ClassAttrDefContext*>(lvalue)) {
			attr_name = utils::get_upper_text(cls_def->IDENTIFIER());
			if (attr_name == "COUNT") {
				report_semantic_error("Class property COUNT is read-only", cls_def);
			}
			is_class_attr = true;
			cls_name = utils::strip_quotes(utils::get_upper_text(cls_def->STRING()));
		}
		else {
			report_internal_error("Unknown attribute definition type", ctx);
		}

		auto typed = m_expr_compiler.compile(ctx->expr());

		m_current_attr->attr_defs.emplace_back(
			std::move(attr_name),
			std::move(typed.func),
			is_class_attr,
			cls_name
		);
	}

	// =========================== GROUP ===========================

	void enterGroup_rule(::PostAnvilParser::Group_ruleContext* ctx) override {
		m_current_kind = RuleKind::GROUP;
		m_current_group = std::make_unique<GroupOperator>();
		m_current_group->new_cls_expr = m_expr_compiler.compileClassExpr(ctx->class_expr());
		m_current_group->source = compileClassSelector(ctx->class_selector());
	}

	void exitGroup_rule(::PostAnvilParser::Group_ruleContext* /*ctx*/) override {
		if (m_current_group) {
			m_program.operators.emplace_back(std::move(m_current_group));
		}
	}

	// =========================== APPEND ===========================

	void enterAppend_rule(::PostAnvilParser::Append_ruleContext* ctx) override {
		m_current_kind = RuleKind::APPEND;
		m_current_append = std::make_unique<AppendOperator>();
		m_current_append->dest_cls_expr = m_expr_compiler.compileClassExpr(ctx->class_expr());
		m_current_append->source = compileClassSelector(ctx->class_selector());
	}

	void exitAppend_rule(::PostAnvilParser::Append_ruleContext* /*ctx*/) override {
		if (m_current_append) {
			m_program.operators.emplace_back(std::move(m_current_append));
		}
	}

	// ============================ SORT ============================

	/**
	 * @brief 编译原地稳定排序规则
	 *
	 * @details 排序键允许 NUM、STR、BOOL 或运行时可比较的 ANY；INST 必须改为其具体属性。
	 */
	void enterSort_rule(::PostAnvilParser::Sort_ruleContext* ctx) override {
		m_current_kind = RuleKind::SORT;
		m_current_sort = std::make_unique<SortOperator>();
		m_current_sort->target = compileClassSelector(ctx->class_selector());

		for (auto* key_ctx : ctx->sort_block()->sort_key()) {
			auto typed = m_expr_compiler.compile(key_ctx->expr());
			if (type_strict_equal(typed.type, Type::T_INST) ||
				type_strict_equal(typed.type, Type::T_ERROR)) {
				report_semantic_error(std::format(
					"SORT key must be NUM, STR, BOOL or ANY, got {}", type_name(typed.type)), key_ctx);
			}

			m_current_sort->keys.emplace_back(
				std::move(typed.func),
				key_ctx->direction()->DESC() != nullptr
			);
		}
	}

	void exitSort_rule(::PostAnvilParser::Sort_ruleContext* /*ctx*/) override {
		if (m_current_sort) {
			m_program.operators.emplace_back(std::move(m_current_sort));
		}
	}

	// =========================== FUNC ===========================

	void enterFunc_rule(::PostAnvilParser::Func_ruleContext* ctx) override {
		m_type_scope.push();
		m_current_func = std::make_unique<FuncOperator>();
		m_current_func->name = utils::get_upper_text(ctx->name);
		if (m_current_func->name == "_AGE_MS") {
			report_semantic_error("_AGE_MS is a reserved built-in function", ctx);
		}
		if (auto it = m_program.functions.find(m_current_func->name);
			it != m_program.functions.end()) {
			if (it->second.is_builtin) {
				report_semantic_error(std::format(
					"Function '{}' is a reserved built-in function", m_current_func->name), ctx);
			}
			report_semantic_error(std::format(
				"Function '{}' already declared", m_current_func->name), ctx);
		}

		// 解析返回类型
		Type ret_type = Type::T_ANY;
		if (ctx->return_type) {
			ret_type = parseType(ctx->return_type);
		}
		auto& function_info = m_program.functions[m_current_func->name];
		function_info.ret_type = ret_type;
		function_info.param_types.clear();
		function_info.is_compiling = true;

		// 编译参数，视为导入的局部变量
		if (ctx->typed_params()) {
			for (auto const* param : ctx->typed_params()->typed_param()) {
				auto name = utils::get_upper_text(param->param_name);
				check_declaration(name, param);
				Type param_type = parseType(param->param_type);
				m_type_scope.set_local(name, param_type);
				m_current_func->param_names.emplace_back(name);
				function_info.param_types.emplace_back(param_type);
			}
		}

		// 编译函数体语句
		auto statements = ctx->stmt_block()->statement();
		std::vector<StatementFunc> body_stmts;
		for (size_t i = 0; i < statements.size(); ++i) {
			body_stmts.emplace_back(compileFuncStatement(statements[i], i + 1 == statements.size()));
		}

		// 生成 CompiledFunc
		auto& param_names = m_current_func->param_names;
		m_current_func->body = [param_names, body_stmts]
		(const std::vector<Val>& args, EvaluationContext& ctx) -> Val
		{
			ctx.push_scope();

			const auto base = std::exchange(ctx.frame_base, ctx.local_stack.size() - 1);
			// 导入参数并执行
			size_t arg_count = std::min(args.size(), param_names.size());
			for (size_t i = 0; i < arg_count; ++i) {
				ctx.define_var(param_names[i], args[i]);
			}
			for (auto& stmt : body_stmts) {
				if (ctx.block_finished()) {
					break;
				}
				stmt(ctx);
			}

			ctx.pop_scope();

			ctx.frame_base = base;
			// 返回计算值
			if (!ctx.is_returned) {
				throw PARuntimeError("Function current branch no return!");
			}
			ctx.is_returned = false;
			return ctx.return_value;
		};
	}

	void exitFunc_rule(::PostAnvilParser::Func_ruleContext* /*ctx*/) override {
		if (m_current_func) {
			auto& function_info = m_program.functions[m_current_func->name];
			function_info.func = m_current_func->body;
			function_info.is_compiling = false;
			m_program.operators.emplace_back(std::move(m_current_func));
		}
		m_type_scope.pop();
	}

	// =========================== Statement ===========================

	/**
	 * @brief 编译函数体变量定义语句闭包
	 *
	 * @param ctx				- StmtVarDefContext 标签
	 * @return StatementFunc	- 语句闭包
	 */
	StatementFunc compileFuncVarDef(::PostAnvilParser::StmtVarDefContext* ctx) {
		std::string name = utils::get_upper_text(ctx->IDENTIFIER());
		check_declaration(name, ctx);
		auto typed = m_expr_compiler.compile(ctx->expr());
		Type declared = parseType(ctx->type());
		if (type_strict_equal(declared, Type::T_ANY)) {
			declared = typed.type;
		}
		if (!type_compatible(declared, typed.type)) {
			auto err = std::format("Local variable '{}' declared as {} but initialized with {}",
				name, type_name(declared), type_name(typed.type));
			report_semantic_error(err, ctx);
		}
		m_type_scope.set_local(name, declared);

		return [name, declared, func = std::move(typed.func)](EvaluationContext& ctx) {
			Val val = func(ctx);
			detail::require_runtime_type(
				val,
				declared,
				std::format("Local variable '{}'", name));
			ctx.define_var(name, std::move(val));
		};
	}

	/**
	 * @brief 编译函数体变量赋值语句闭包
	 *
	 * @param ctx				- StmtAssignContext 标签
	 * @return StatementFunc	- 语句闭包
	 */
	StatementFunc compileFuncAssign(::PostAnvilParser::StmtAssignContext* ctx) {
		std::string name = utils::get_upper_text(ctx->IDENTIFIER());
		auto typed = m_expr_compiler.compile(ctx->expr());

		Type existing;
		if (!m_type_scope.contains_local(name) && (m_states.contains(name) || m_dynamic || m_reduce || m_connect)) {
			report_semantic_error("Cannot assign global or STATE variable in this block", ctx);
		}
		if (name == m_pending) report_semantic_error("Pending loop variable is read-only", ctx);
		if (!m_type_scope.lookup(name, existing)) {
			report_semantic_error("Assignment to undeclared variable '" + name + "'", ctx);
		}
		if (existing == Type::T_HISTORY) report_semantic_error("HISTORY rows are read-only", ctx);
		if (!type_compatible(existing, typed.type)) {
			auto err = std::format("Type mismatch: variable '{}' is {}, assigned {}",
				name, type_name(existing), type_name(typed.type));
			report_semantic_error(err, ctx);
		}
		// 赋值并不改变变量类型

		return [name, existing, func = std::move(typed.func)](EvaluationContext& ctx) {
			Val val = func(ctx);
			detail::require_runtime_type(
				val,
				existing,
				std::format("Variable '{}'", name));
			ctx.set_var(name, val);
		};
	}

	/**
	 * @brief 编译函数体 if 控制语句闭包
	 *
	 * @param ctx				- IfStmtContext 标签
	 * @return StatementFunc	- 语句闭包
	 */
	StatementFunc compileIfStmt(::PostAnvilParser::IfStmtContext* ctx) {
		struct Branch {
			BoolFunc cond;
			std::vector<StatementFunc> stmts;
		};
		std::vector<Branch> branches;

		// IF
		if (auto* if_ctx = ctx->ifBranch()) {
			m_type_scope.push();

			auto if_cond = m_expr_compiler.compileAsBool(if_ctx->expr()->or_expr());
			std::vector<StatementFunc> if_stmts;
			for (auto* stmt : if_ctx->stmt_block()->statement()) {
				if_stmts.emplace_back(compileFuncStatement(stmt));
			}
			branches.emplace_back(std::move(if_cond), std::move(if_stmts));

			m_type_scope.pop();
		}

		// ELIF
		for (auto* elif_ctx : ctx->elifBranch()) {
			m_type_scope.push();
			auto cond = m_expr_compiler.compileAsBool(elif_ctx->expr()->or_expr());
			std::vector<StatementFunc> stmts;
			for (auto* stmt : elif_ctx->stmt_block()->statement()) {
				stmts.emplace_back(compileFuncStatement(stmt));
			}
			branches.emplace_back(std::move(cond), std::move(stmts));
			m_type_scope.pop();
		}

		// ELSE
		std::vector<StatementFunc> else_stmts;
		if (auto* else_ctx = ctx->elseBranch()) {
			m_type_scope.push();
			for (auto* stmt : else_ctx->stmt_block()->statement()) {
				else_stmts.emplace_back(compileFuncStatement(stmt));
			}
			m_type_scope.pop();
		}
		branches.emplace_back([](EvaluationContext&) { return true; },
			std::move(else_stmts));

		// 生成闭包：依次判断 if -> elif -> else
		return [branches = std::move(branches)](EvaluationContext& ctx) {
			for (const auto& branch : branches) {
				if (!branch.cond(ctx)) {
					continue;
				}
				ctx.push_scope();
				for (auto& stmt : branch.stmts) {
					if (ctx.block_finished()) {
						break;
					}
					stmt(ctx);
				}
				ctx.pop_scope();
				return;  // 执行完当前分支后立即返回
			}
		};
	}

	/**
	 * @brief 编译函数体 for 循环语句闭包
	 *
	 * @param ctx				- ForStmtContext 标签
	 * @return StatementFunc	- 语句闭包
	 */
	StatementFunc compileForStmt(::PostAnvilParser::ForStmtContext* ctx) {
		m_type_scope.push();
		std::string loop_var = utils::get_upper_text(ctx->IDENTIFIER());
		auto* source = ctx->for_source();
		StrFunc class_expr;
		if (loop_var == m_pending) report_semantic_error("Cannot shadow pending variable", ctx);
		enum class ForSourceKind { CLASS, ALL_CLASSES, KEPT, PENDING, MEMBERS, HISTORY_ROWS };
		std::string window;
		std::size_t offset = 0;
		auto outer_pending = m_pending;
		ForSourceKind source_kind = ForSourceKind::CLASS;
		Type loop_type = Type::T_INST;
		if (source->history) {
			if (m_type_scope.checkup(loop_var + ".$age")) {
				report_semantic_error("Cannot shadow a HISTORY row", ctx);
			}
			m_type_scope.set_local(loop_var + ".$age", Type::T_NUM);
			window = utils::get_upper_text(source->history);
			offset = window_size(source->offset, ctx);
			if (!m_windows.contains(window) || offset > m_windows.at(window).depth) {
				report_semantic_error("Unknown history or offset exceeds KEEP", ctx);
			}
			source_kind = ForSourceKind::HISTORY_ROWS;
			loop_type = Type::T_HISTORY; // 历史记录只能通过声明过的字段读取
			for (const auto& [field, type] : m_windows.at(window).fields) {
				m_type_scope.set_local(loop_var + "." + field, type);
			}
		}
		else if (source->class_group()) {
			auto* group = source->class_group();
			auto group_name = utils::get_upper_text(group->IDENTIFIER());
			if (group_name == "PENDING") {
				if (!m_dynamic) report_semantic_error("@PENDING requires SELECT BY", ctx);
				source_kind = ForSourceKind::PENDING;
				m_pending = loop_var;
			}
			else if (group_name == "MEMBERS") {
				if (!m_reduce) report_semantic_error("@MEMBERS requires REDUCE", ctx);
				source_kind = ForSourceKind::MEMBERS;
			}
			else if (group_name == "KEPT") {
				if (!m_selecting) {
					report_semantic_error("@KEPT is only available inside SELECT", group);
				}
				source_kind = ForSourceKind::KEPT;
			}
			else {
				parseBuiltinGroup(group);
				source_kind = ForSourceKind::ALL_CLASSES;
				loop_type = Type::T_STR;
			}
		}
		else if (source->ALL_INST()) {
			class_expr = [](EvaluationContext&) { return std::string(Scene::ALL_INST_CLASS); };
		}
		else {
			class_expr = m_expr_compiler.compileAsStr(source->expr());
		}
		m_type_scope.set_local(loop_var, loop_type);

		std::vector<StatementFunc> body_stmts;
		++m_loop_depth;
		for (auto* stmt : ctx->stmt_block()->statement()) {
			body_stmts.emplace_back(compileFuncStatement(stmt));
		}
		--m_loop_depth;
		m_pending = outer_pending;
		m_type_scope.pop();

		return [loop_var, class_expr, source_kind, window, offset, body = std::move(body_stmts)](EvaluationContext& ctx) {
			auto visit = [&](Val value, const detail::str_map<Val>* row = nullptr, double age = 0) {
				ctx.push_scope();
				if (row) {
					for (const auto& [key, val] : *row) ctx.define_var(loop_var + "." + key, val);
					ctx.define_var(loop_var + ".$age", age);
				}
				else ctx.define_var(loop_var, std::move(value));
				for (const auto& stmt : body) {
					stmt(ctx);
					if (ctx.block_finished()) break;
				}
				ctx.pop_scope();
				using Control = EvaluationContext::LoopControl;
				const auto control = std::exchange(ctx.loop_control, Control::None);
				return ctx.is_returned || control == Control::Break;
			};
			if (source_kind == ForSourceKind::ALL_CLASSES) {
				for (const auto& name : ctx.scene.cls_names()) {
					if (visit(name)) break;
				}
				return;
			}
			if (source_kind == ForSourceKind::HISTORY_ROWS) {
				auto it = ctx.previous->history.find(window);
				if (it == ctx.previous->history.end() || it->second.size() < offset) return;
				const auto& frame = *it->second[offset - 1];
				const double age = (ctx.timestamp_us - frame.timestamp_us) / 1000.0;
				for (const auto& row : frame.rows) if (visit({}, &row, age)) break;
				return;
			}
			std::string cls_name = class_expr ? class_expr(ctx) : ctx.selection_class;
			utils::to_upper_inplace(cls_name);
			if (!ctx.scene.cls_exists(cls_name)) return;

			const auto& ids = source_kind == ForSourceKind::KEPT ? ctx.kept :
				source_kind == ForSourceKind::PENDING ? ctx.pending :
				source_kind == ForSourceKind::MEMBERS ? ctx.members : ctx.scene.cls_insts(cls_name);
			for (const auto id : ids) {
				auto current = ctx.enter_instance({ id, cls_name });
				if (visit(ctx.curr_handle)) break;
			}
		};
	}

	/**
	 * @brief 编译函数体表达式语句闭包，支持可能有副作用的语句
	 *
	 * @param ctx				- StmtExprContext 标签
	 * @return StatementFunc	- 语句闭包
	 */
	StatementFunc compileExprStmt(
		::PostAnvilParser::StmtExprContext* ctx,
		bool implicit_return)
	{
		auto typed = m_expr_compiler.compile(ctx->expr());
		if (implicit_return) {
			if (auto it = m_program.functions.find(m_current_func->name);
				it != m_program.functions.end())
			{
				Type declared = it->second.ret_type;
				if (!type_compatible(declared, typed.type)) {
					auto err = std::format("Return type mismatch: function declared {}, but returns {}",
						type_name(declared), type_name(typed.type));
					report_semantic_error(err, ctx);
				}
			}
			return [func = std::move(typed.func)](EvaluationContext& ctx) {
				Val val = func(ctx);
				ctx.do_return(std::move(val));
			};
		}
		return [func = std::move(typed.func)](EvaluationContext& ctx) {
			(void)func(ctx);
		};
	}

	/**
	 * @brief 编译返回语句闭包
	 *
	 * @param ctx				- StmtReturnContext 标签
	 * @return StatementFunc	- 状态闭包
	 */
	StatementFunc compileFuncReturn(::PostAnvilParser::StmtReturnContext* ctx) {
		auto typed = m_expr_compiler.compile(ctx->expr());
		if (m_reduce) report_semantic_error("Use KEEP or EMIT inside REDUCE", ctx);
		if (m_selecting || m_connect) {
			if (!type_compatible(typed.type, Type::T_BOOL)) {
				report_semantic_error(m_connect ? "CONNECT must return BOOL" : "SELECT must return BOOL", ctx);
			}
		}
		else if (auto it = m_program.functions.find(m_current_func->name);
			it != m_program.functions.end())
		{
			Type declared = it->second.ret_type;
			if (!type_compatible(declared, typed.type)) {
				auto err = std::format("Return type mismatch: function declared {}, but returns {}",
					type_name(declared), type_name(typed.type));
				report_semantic_error(err, ctx);
			}
		}

		return [func = std::move(typed.func)](EvaluationContext& ctx) {
			Val val = func(ctx);
			ctx.do_return(std::move(val));
		};
	}

	// 编译单条语句
	StatementFunc compileFuncStatement(
		::PostAnvilParser::StatementContext* ctx,
		bool implicit_return = false)
	{
		if (auto* rescore = dynamic_cast<::PostAnvilParser::StmtRescoreContext*>(ctx)) {
			auto name = utils::get_upper_text(rescore->IDENTIFIER());
			if (name != m_pending) report_semantic_error("RESCORE requires the current @PENDING item", ctx);
			return [name, score = numeric(rescore->expr())](EvaluationContext& ctx) {
				auto id = ctx.get_var(name).as_inst().id;
				auto value = score(ctx).as_num();
				if (!std::isfinite(value)) throw PARuntimeError("RESCORE must be finite");
				if (!ctx.changes.emplace(id, value).second) throw PARuntimeError("Duplicate RESCORE");
			};
		}
		if (auto* emit = dynamic_cast<::PostAnvilParser::StmtEmitContext*>(ctx)) {
			return compileEmit(emit->emit_box());
		}
		if (auto* control = dynamic_cast<::PostAnvilParser::StmtLoopControlContext*>(ctx)) {
			if (!m_loop_depth) report_semantic_error("BREAK and CONTINUE require a FOR loop", ctx);
			using Control = EvaluationContext::LoopControl;
			auto action = control->BREAK() ? Control::Break : Control::Continue;
			return [action](EvaluationContext& ctx) { ctx.loop_control = action; };
		}
		if (auto* varDef = dynamic_cast<::PostAnvilParser::StmtVarDefContext*>(ctx)) {
			return compileFuncVarDef(varDef);
		}
		if (auto* assign = dynamic_cast<::PostAnvilParser::StmtAssignContext*>(ctx)) {
			return compileFuncAssign(assign);
		}
		if (auto* ifStmt = dynamic_cast<::PostAnvilParser::StmtIfContext*>(ctx)) {
			return compileIfStmt(ifStmt->ifStmt());		// 编译通用if语句
		}
		if (auto* forStmt = dynamic_cast<::PostAnvilParser::StmtForContext*>(ctx)) {
			return compileForStmt(forStmt->forStmt());	// 编译通用for语句
		}
		if (auto* exprStmt = dynamic_cast<::PostAnvilParser::StmtExprContext*>(ctx)) {
			if (m_reduce && utils::get_upper_text(exprStmt) == "KEEP") {
				return [](EvaluationContext& ctx) { ctx.do_return(false); };
			}
			return compileExprStmt(exprStmt, implicit_return);
		}
		if (auto* retStmt = dynamic_cast<::PostAnvilParser::StmtReturnContext*>(ctx)) {
			return compileFuncReturn(retStmt);
		}
		report_internal_error("Unknown func_statement type", ctx);
	}

	// ======================== Helpers ============================

	void check_declaration(const std::string& name, const antlr4::ParserRuleContext* ctx) const {
		if (m_type_scope.contains_current(name) || name == m_pending) {
			report_semantic_error(std::format("Variable '{}' already declared in this scope", name), ctx);
		}
	}

	std::string parseBuiltinGroup(::PostAnvilParser::Class_groupContext* ctx) {
		auto name = utils::get_upper_text(ctx->IDENTIFIER());
		if (name != "ALL_CLASS") {
			report_semantic_error(std::format(
				"Unknown class group '@{}'; available built-in group is @ALL_CLASS",
				name), ctx);
		}
		return name;
	}

	ClassSelector compileClassSelector(
		::PostAnvilParser::Class_selectorContext* ctx)
	{
		ClassSelector selector;
		if (ctx->class_group()) {
			parseBuiltinGroup(ctx->class_group());
			selector.kind = ClassSelector::Kind::ALL_CLASSES;
			return selector;
		}

		for (auto* class_expr : ctx->class_expr()) {
			selector.class_exprs.emplace_back(m_expr_compiler.compileClassExpr(class_expr));
		}
		return selector;
	}

	/**
	 * @brief 解析类型节点为 Type 枚举
	 */
	static Type parseType(::PostAnvilParser::TypeContext* ctx) {
		using enum postanvil::Type;
		if (!ctx)			report_internal_error("ParseType called with null context", ctx);
		if (ctx->NUM())		return T_NUM;
		if (ctx->STR())		return T_STR;
		if (ctx->BOOL())	return T_BOOL;
		if (ctx->INST())	return T_INST;
		if (ctx->ANY())		return T_ANY;
		report_internal_error("Invalid type context in parseType", ctx);
	}

private:
	//====================== Operators ======================//

	std::unique_ptr<FilterOperator>		m_current_filter;
	std::unique_ptr<AttributeOperator>	m_current_attr;
	std::unique_ptr<GroupOperator>		m_current_group;
	std::unique_ptr<AppendOperator>		m_current_append;
	std::unique_ptr<SortOperator>		m_current_sort;
	std::unique_ptr<FuncOperator>		m_current_func;
	std::unique_ptr<VarDefOperator>		m_current_vardef;

	//====================== Context ======================//

	detail::ScopeChain<Type>			m_type_scope;						// 变量类型作用域，局部变量、全局变量、函数参数
	struct Window {
		std::size_t depth;
		detail::str_map<Type> fields;
	};
	detail::str_map<Window> m_windows;
	detail::str_map<Type> m_states;
	std::unordered_set<std::string> m_next;
	std::string m_pending;
	bool m_dynamic = false, m_connect = false, m_reduce = false;
	unsigned m_loop_depth = 0;
	bool m_selecting = false;
	RuleKind							m_current_kind = RuleKind::FILTER;	// 当前编译的规则类型
	CompiledProgram						m_program;							// 编译程序

	//====================== SubCompiler ======================//
	TreeExprCompiler					m_expr_compiler;
};

} // namespace postanvil
