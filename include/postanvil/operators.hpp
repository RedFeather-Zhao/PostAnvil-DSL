/**
 * @file   operators.hpp
 * @brief  PostAnvil 算子层次结构，定义评估上下文和各类变换算子
 *
 * @author RedFeather-Zhao
 * @date   June 2026
 * @copyright Copyright (c) 2026 RedFeather-Zhao, All Rights Reserved.
 */

#pragma once

#include <vector>
#include <deque>
#include <memory>
#include <algorithm>
#include <cmath>
#include <numeric>
#include <utility>

#include "type.hpp"
#include "scene.hpp"
#include "runtime_check.hpp"


namespace postanvil {

// ========================== Eval Struct ============================

/**
 * @brief 编译后的的函数体闭包
 *
 */
using CompiledFunc = std::function<Val(
	const std::vector<Val>&		args,					//< 参数值列表
	EvaluationContext&			ctx						//< 评估上下文
)>;

/**
 * @brief 函数信息结构体，包含函数体、返回类型和参数类型列表
 *
 */
struct FunctionInfo {
	CompiledFunc				func;					//< 编译后的的函数体闭包
	Type						ret_type;				//< 返回类型
	std::vector<Type>			param_types;			//< 参数类型列表
	bool						is_builtin = false;		//< 是否为内置函数
	bool						is_compiling = false;	//< 函数体是否仍在编译，用于拒绝递归调用
};

struct FrameSnapshot {
	std::uint64_t timestamp_us;
	std::vector<detail::str_map<Val>> rows;
};

struct StreamState {
	detail::str_map<Val> values;
	detail::str_map<std::deque<std::shared_ptr<const FrameSnapshot>>> history;
};

/// 只在一次求值中持有场景、局部变量和待提交的状态。
struct EvaluationContext {
	/**
	 * @brief 构造评估上下文
	 *
	 * @param s 初始场景
	 */
	explicit EvaluationContext(const Scene& s)
		: scene(s), is_returned(false)
	{}

	/**
	 * @brief 当前实例上下文守卫，离开作用域时恢复原实例句柄
	 *
	 */
	class CurrentInstanceScope {
	public:
		CurrentInstanceScope(EvaluationContext& context, InstanceHandle handle)
			: m_context(&context),
			  m_previous_handle(context.curr_handle)
		{
			handle = context.bind_handle(std::move(handle));
			context.curr_handle = std::move(handle);
		}

		CurrentInstanceScope(const CurrentInstanceScope&) = delete;
		CurrentInstanceScope& operator=(const CurrentInstanceScope&) = delete;
		CurrentInstanceScope(CurrentInstanceScope&& other) noexcept
			: m_context(std::exchange(other.m_context, nullptr)),
			  m_previous_handle(std::move(other.m_previous_handle))
		{}

		~CurrentInstanceScope() {
			if (!m_context) {
				return;
			}
			m_context->curr_handle = std::move(m_previous_handle);
		}


	private:
		EvaluationContext*	m_context;
		InstanceHandle		m_previous_handle;
	};

	[[nodiscard]]
	CurrentInstanceScope enter_instance(InstanceHandle handle) {
		return CurrentInstanceScope(*this, std::move(handle));
	}

	/**
	 * @brief 为内部构造的未绑定句柄补充当前 Scene 归属，并校验已绑定句柄
	 */
	[[nodiscard]]
	InstanceHandle bind_handle(InstanceHandle handle) const {
		if (!handle.scene_identity) {
			if (handle.creation) throw PARuntimeError("Incomplete instance handle");
			return scene.make_handle(handle.id, std::move(handle.cls_name));
		}
		scene.require_handle_owner(handle);
		return handle;
	}

	void push_scope() {
		local_stack.emplace_back();
	}

	void pop_scope() {
		local_stack.pop_back();
	}

	/**
	 * @brief 获取当前作用域局部/全局变量
	 * 
	 * @param name	- 变量名
	 * @return Val	- 变量值
	 */
	Val get_var(const std::string& name) const {
		// 从最近的局部作用域向上查找
		for (auto i = local_stack.size(); i > frame_base; --i) {
			auto& scope = local_stack[i - 1];
			if (auto found = scope.find(name); found != scope.end()) {
				return found->second;
			}
		}

		// 未找到则查找全局变量
		return scene.io_value(name);
	}

	/**
	 * @brief 在当前最内层作用域声明局部变量
	 * @details 无局部作用域时写入全局变量。该函数只用于变量声明、函数参数
	 *          和循环变量绑定，不用于普通赋值。
	 *
	 * @param name	- 变量名
	 * @param val	- 变量初值
	 */
	void define_var(const std::string& name, Val val) {
		if (local_stack.empty()) {
			scene.io_set(name, std::move(val));
			return;
		}
		local_stack.back()[name] = std::move(val);
	}

	/**
	 * @brief 给已声明的变量赋值
	 * @details 从最内层向外查找局部变量，找到则更新最近的绑定；若没有
	 *          同名局部变量，则更新全局变量，不会隐式创建新的局部变量。
	 *
	 * @param name	- 变量名
	 * @param val	- 变量新值
	 */
	void set_var(const std::string& name, const Val& val) {
		for (auto i = local_stack.size(); i > frame_base; --i) {
			auto& scope = local_stack[i - 1];
			if (auto found = scope.find(name); found != scope.end()) {
				found->second = val;
				return;
			}
		}
		if (readonly_globals) throw PARuntimeError("Global write in a read-only block");
		scene.io_set(name, val);
	}

	/**
	 * @brief 执行返回调用，保存缓存结果
	 */
	void do_return(Val&& val) {
		is_returned = true;
		return_value = std::move(val);
	}
public:

	Scene scene;									// 当前场景，被算子逐步变换

	detail::str_map<FunctionInfo> functions;		// 函数注册表

	std::vector<detail::str_map<Val>> local_stack;	// 栈空间，存储局部变量
	std::size_t frame_base = 0;
	bool readonly_globals = false;
	const StreamState* previous = nullptr;
	StreamState* next = nullptr;
	std::uint64_t timestamp_us = 0;

	// 分数按当前类别独立保存，提交本轮之前始终读取旧值。
	Scene::InstIdList pending, members;
	std::unordered_map<InstId, double> scores, changes;
	std::optional<Instance> emitted;
	bool union_mask = false;

	// SELECT 每个类别独立维护，只有已通过选择的 ID 可见。
	Scene::InstIdList kept;
	std::string selection_class;
	enum class LoopControl { None, Break, Continue };
	LoopControl loop_control = LoopControl::None;
	bool block_finished() const {
		return is_returned || loop_control != LoopControl::None;
	}
	InstanceHandle curr_handle;						// 当前实例及其类名上下文
	bool is_returned			= true;				// 当前函数返回
	Val return_value;								// 函数返回缓存
};

/**
 * @brief 类别选择器：单个/临时多类别，或内置类别组
 */
struct ClassSelector {
	enum class Kind {
		CLASSES,
		ALL_CLASSES,
	};

	Kind kind = Kind::CLASSES;
	std::vector<StrFunc> class_exprs;

	[[nodiscard]]
	std::vector<std::string> resolve_classes(EvaluationContext& ctx) const {
		if (kind == Kind::ALL_CLASSES) {
			return ctx.scene.cls_names();
		}
		std::vector<std::string> names;
		names.reserve(class_exprs.size());
		for (const auto& expression : class_exprs) {
			auto name = expression(ctx);
			if (std::ranges::find(names, name) == names.end()) {
				names.emplace_back(std::move(name));
			}
		}
		return names;
	}
};

// ========================= Operator ============================

/**
 * @brief 算子类型枚举
 */
enum class OperatorKind {
	OP_BASE,      // 基类，抽象类型
	OP_SELECT, OP_FUSE, OP_MEMORY,
	OP_FILTER,    // 过滤算子
	OP_ATTRIBUTE, // 属性算子
	OP_GROUP,     // 分组算子
	OP_APPEND,    // 追加算子
	OP_SORT,      // 排序算子
	OP_FUNC,      // 函数算子
	OP_VARDEF,    // 变量定义算子
	OP_IMPORT,    // 导入算子
	OP_EXPORT,    // 导出算子
};

static const char* operation_kind_to_string(OperatorKind kind) {
	switch (kind) {
	using enum postanvil::OperatorKind;
	case OP_BASE:		return "BASE";
	case OP_FUSE: return "FUSE";
	case OP_MEMORY: return "MEMORY";
	case OP_SELECT:     return "SELECT";
	case OP_FILTER:		return "FILTER";
	case OP_ATTRIBUTE:	return "ATTRIBUTE";
	case OP_GROUP:		return "GROUP";
	case OP_APPEND:		return "APPEND";
	case OP_SORT:		return "SORT";
	case OP_FUNC:		return "FUNC";
	case OP_VARDEF:		return "VARDEF";
	case OP_IMPORT:		return "IMPORT";
	case OP_EXPORT:		return "EXPORT";
	default:			return "UNKNOWN";
	}
}

/**
 * @brief 场景算子的抽象基类
 */
struct SceneOperator {
	OperatorKind kind = OperatorKind::OP_BASE;

public:
	explicit SceneOperator(OperatorKind kind_ = OperatorKind::OP_BASE) : kind(kind_)
	{}

	virtual ~SceneOperator() = default;

	/**
	 * @brief 对上下文应用算子变换
	 * @param ctx 评估上下文，将被就地修改
	 */
	virtual void apply(EvaluationContext& ctx) const = 0;

};

struct MemoryOperator : SceneOperator {
	StatementFunc run;
	explicit MemoryOperator(StatementFunc fn) : SceneOperator(OperatorKind::OP_MEMORY), run(std::move(fn)) {}
	void apply(EvaluationContext& ctx) const override { run(ctx); }
};

inline void run_block(EvaluationContext& ctx, const std::vector<StatementFunc>& body) {
	for (const auto& stmt : body) {
		stmt(ctx);
		if (ctx.block_finished()) break;
	}
	ctx.pop_scope();
	if (!std::exchange(ctx.is_returned, false)) {
		throw PARuntimeError("Expected RETURN, KEEP or EMIT on this path");
	}
}

struct SelectOperator : SceneOperator {
	ClassSelector target;
	std::string candidate, write;
	std::vector<StatementFunc> body;
	ValFunc initial;
	bool descending = true;

	SelectOperator() : SceneOperator(OperatorKind::OP_SELECT) {}

	void apply(EvaluationContext& ctx) const override {
		for (const auto& name : target.resolve_classes(ctx)) {
			if (!ctx.scene.cls_exists(name)) continue;
			ctx.selection_class = name;
			ctx.kept.clear();
			const auto& ids = ctx.scene.cls_insts(name);
			ctx.kept.reserve(ids.size());
			auto visit = [&](InstId id) {
				auto scope = ctx.enter_instance({ id, name });
				ctx.push_scope();
				ctx.define_var(candidate, ctx.curr_handle);
				for (const auto& stmt : body) {
					stmt(ctx);
					if (ctx.is_returned) break;
				}
				ctx.pop_scope();
				if (!std::exchange(ctx.is_returned, false) || ctx.return_value.type() != Type::T_BOOL) {
					throw PARuntimeError("SELECT must return BOOL for each candidate");
				}
				if (ctx.return_value.as_bool()) {
					ctx.kept.push_back(id);
					for (auto [other, score] : ctx.changes) ctx.scores.at(other) = score;
				}
				ctx.changes.clear();
			};

			if (!initial) {
				for (auto id : ids) visit(id);
			}
			else {
				ctx.readonly_globals = true;
				ctx.pending = ids;
				for (auto id : ids) {
					auto scope = ctx.enter_instance({ id, name });
					double score = initial(ctx).as_num();
					if (!std::isfinite(score)) throw PARuntimeError("SELECT score must be finite");
					ctx.scores.emplace(id, score);
				}
				// 同分取输入顺序靠前的候选。移除后才允许遍历 @PENDING。
				while (!ctx.pending.empty()) {
					auto best = std::min_element(ctx.pending.begin(), ctx.pending.end(), [&](auto a, auto b) {
						return descending ? ctx.scores.at(a) > ctx.scores.at(b) : ctx.scores.at(a) < ctx.scores.at(b);
					});
					auto id = *best;
					ctx.pending.erase(best);
					visit(id);
				}
				if (!write.empty()) {
					for (auto id : ctx.kept) {
						const auto value = ctx.scores.at(id);
						if (write == "CONF" && (value < 0 || value > 1)) {
							throw PARuntimeError("WRITE conf requires a score in [0,1]");
						}
						ctx.scene.inst_set_prop(ctx.scene.inst_handle(double(id)), write, value);
					}
				}
				ctx.scores.clear();
				ctx.readonly_globals = false;
			}
			ctx.scene.cls_set_insts(name, std::move(ctx.kept));
		}
	}
};

// ====================== FilterOperator ========================

struct FilterOperator : SceneOperator {
	ClassSelector target;
	std::vector<BoolFunc> conditions; // 过滤条件列表，全部满足才保留

	FilterOperator() : SceneOperator(OperatorKind::OP_FILTER) {}

	void apply(EvaluationContext& ctx) const override
	{
		auto is_valid = [&](InstId id, const std::string& cls_name) {
			auto scope = ctx.enter_instance(InstanceHandle{ id, cls_name });
			return std::ranges::all_of(conditions, [&](const auto& cond) {
				return cond(ctx);
			});
		};

		auto filter_instances = [&](const std::string& cls_name) {
			auto ids = ctx.scene.cls_insts(cls_name);
			std::erase_if(ids, [&](InstId id) {
				return !is_valid(id, cls_name);
			});
			ctx.scene.cls_set_insts(cls_name, std::move(ids));
		};

		for (const auto& cls_name : target.resolve_classes(ctx)) {
			if (ctx.scene.cls_exists(cls_name)) {
				filter_instances(cls_name);
			}
		}
	}
};

// ====================== AttributeOperator =====================

/**
 * @brief 属性算子，为实例添加计算字段
 */
struct AttributeOperator : SceneOperator {
	ClassSelector target;
	/**
	 * @brief 属性定义
	 */
	struct AttrDef {
		std::string name;				// 属性名
		ValFunc expression;				// 求值表达式
		bool is_class_attr = false;		// 是否为类别级属性
		std::string cls_name;			// 类别名，仅类别属性有效
	};

	std::vector<AttrDef> attr_defs;

	AttributeOperator() : SceneOperator(OperatorKind::OP_ATTRIBUTE) {}

	void apply(EvaluationContext& ctx) const override
	{
		auto compute_attrs = [&](const std::string& cls_name, const Scene::InstIdList& ids) {
			// 逐语句计算
			for (const auto& def : attr_defs) {
				if (def.is_class_attr) {
					// 类属性赋值
					Val val = def.expression(ctx);
					ctx.scene.cls_set_prop(def.cls_name, def.name, std::move(val));
				}
				else {
					// 实例属性
					for (const auto id : ids) {
						auto scope = ctx.enter_instance(InstanceHandle{ id, cls_name });
						Val val = def.expression(ctx);
						ctx.scene.inst_set_prop(ctx.curr_handle, def.name, std::move(val));
					}
				}
			}
		};

		for (const auto& cls_name : target.resolve_classes(ctx)) {
			ctx.scene.cls_create(cls_name);
			compute_attrs(cls_name, ctx.scene.cls_insts(cls_name));
		}
	}
};

// ====================== GroupOperator =========================

/**
 * @brief 分组算子，从源类别中挑选实例创建新类别
 */
struct GroupOperator : SceneOperator {
	StrFunc new_cls_expr;
	ClassSelector source;
	std::vector<BoolFunc> conditions;

	GroupOperator() : SceneOperator(OperatorKind::OP_GROUP) {}

	void apply(EvaluationContext& ctx) const override {
		auto new_cls_name = new_cls_expr(ctx);

		Scene::InstIdList selected;
		std::unordered_set<InstId> selected_ids;
		auto select = [&](InstId id, std::optional<std::string> cls_name) {
			auto scope = ctx.enter_instance(InstanceHandle{ id, std::move(cls_name) });
			bool all_pass = std::ranges::all_of(conditions, [&](const auto& cond) {
				return cond(ctx);
			});
			if (all_pass && selected_ids.emplace(id).second) {
				selected.emplace_back(id);
			}
		};

		for (const auto& cls_name : source.resolve_classes(ctx)) {
			if (!ctx.scene.cls_exists(cls_name)) { continue; }
			for (const auto id : ctx.scene.cls_insts(cls_name)) {
				select(id, cls_name);
			}
		}
		ctx.scene.cls_set_insts(new_cls_name, std::move(selected));
	}
};

// ====================== AppendOperator ========================

/**
 * @brief 追加算子，将源类别中满足条件的实例追加到目标类别
 */
struct AppendOperator : SceneOperator {
	StrFunc dest_cls_expr;
	ClassSelector source;
	std::vector<BoolFunc> conditions;

	AppendOperator() : SceneOperator(OperatorKind::OP_APPEND) {}

	void apply(EvaluationContext& ctx) const override {
		auto dest_cls_name = dest_cls_expr(ctx);

		Scene::InstIdList selected;
		std::unordered_set<InstId> selected_ids;
		auto select = [&](InstId id, std::optional<std::string> cls_name) {
			auto scope = ctx.enter_instance(InstanceHandle{ id, std::move(cls_name) });
			bool all_pass = std::ranges::all_of(conditions, [&](const auto& cond) {
				return cond(ctx);
			});
			if (all_pass && selected_ids.emplace(id).second) {
				selected.emplace_back(id);
			}
		};

		for (const auto& cls_name : source.resolve_classes(ctx)) {
			if (!ctx.scene.cls_exists(cls_name)) { continue; }
			for (const auto id : ctx.scene.cls_insts(cls_name)) {
				select(id, cls_name);
			}
		}
		for (const auto id : selected) {
			ctx.scene.cls_add_inst(dest_cls_name, id);
		}
	}
};

// ======================= SortOperator =========================

/**
 * @brief 对目标类别执行原地稳定排序
 * @details 每个实例的全部排序键在排序前仅求值一次；多个键按声明顺序进行字典序比较。
 *          所有键均相等时 stable_sort 保留实例原有顺序。
 */
struct SortOperator : SceneOperator {
	ClassSelector target;
	/**
	 * @brief 排序键及排序方向
	 */
	struct Key {
		ValFunc expression;
		bool descending = false;
	};

	std::vector<Key> keys;

	SortOperator() : SceneOperator(OperatorKind::OP_SORT) {}

	void apply(EvaluationContext& ctx) const override {
		auto sort_instances = [&](const std::string& cls_name) {
			auto ids = ctx.scene.cls_insts(cls_name);
			if (ids.empty() || keys.empty()) {
				return;
			}

			// 装饰阶段：预先缓存每个实例的全部键，避免排序比较器重复执行 DSL 表达式。
			std::vector<std::vector<Val>> cached_keys(ids.size());
			for (std::size_t i = 0; i < ids.size(); ++i) {
				auto scope = ctx.enter_instance(InstanceHandle{ ids[i], cls_name });
				auto& values = cached_keys[i];
				values.reserve(keys.size());
				for (const auto& key : keys) {
					const auto& value = values.emplace_back(key.expression(ctx));
					if (value.type() == Type::T_INST) {
						throw PARuntimeError("SORT does not support INST keys; sort by an instance property instead");
					}
					if (value.type() == Type::T_NUM && std::isnan(value.as_num())) {
						throw PARuntimeError("SORT key cannot be NaN");
					}
					const auto expected = cached_keys.front()[values.size() - 1].type();
					if (value.type() != expected) {
						throw PARuntimeError(std::format("SORT key type mismatch: {} vs {}",
							type_name(expected), type_name(value.type())));
					}
				}
			}

			if (ids.size() == 1) return;

			// 仅排序下标，完成后一次性重排 ID，不移动 Instance。
			std::vector<std::size_t> order(ids.size());
			std::iota(order.begin(), order.end(), 0);
			std::stable_sort(order.begin(), order.end(), [&](std::size_t lhs, std::size_t rhs) {
				for (std::size_t key_index = 0; key_index < keys.size(); ++key_index) {
					const int comparison = compare_key_values(
						cached_keys[lhs][key_index], cached_keys[rhs][key_index]);
					if (comparison == 0) {
						continue;
					}
					return keys[key_index].descending ? comparison > 0 : comparison < 0;
				}
				return false;
			});

			Scene::InstIdList sorted;
			sorted.reserve(ids.size());
			for (const auto index : order) {
				sorted.emplace_back(ids[index]);
			}
			ctx.scene.cls_set_insts(cls_name, std::move(sorted));
		};

		for (const auto& cls_name : target.resolve_classes(ctx)) {
			// 不存在类别按空集合处理，排序为空操作。
			if (ctx.scene.cls_exists(cls_name)) {
				sort_instances(cls_name);
			}
		}
	}

private:
	/**
	 * @brief 对排序键执行严格全序比较
	 * @return 小于返回 -1，相等返回 0，大于返回 1
	 * @note 数值排序不使用 Val 比较中的 epsilon，确保比较器满足严格弱序要求。
	 */
	static int compare_key_values(const Val& lhs, const Val& rhs) {
		switch (lhs.type()) {
		using enum postanvil::Type;
		case T_NUM: {
			const double a = lhs.as_num();
			const double b = rhs.as_num();
			return a < b ? -1 : (a > b ? 1 : 0);
		}
		case T_STR: {
			const auto& a = std::get<std::string>(lhs.data);
			const auto& b = std::get<std::string>(rhs.data);
			return a < b ? -1 : (a > b ? 1 : 0);
		}
		case T_BOOL: {
			const bool a = lhs.as_bool();
			const bool b = rhs.as_bool();
			return a == b ? 0 : (a ? 1 : -1);
		}
		default:
			throw PARuntimeError(std::format("SORT key has unsupported type {}", type_name(lhs.type())));
		}
	}
};

// ====================== FuncOperator ==========================

/**
 * @brief 函数算子，注册自定义函数到上下文
 * @details 函数不通过 apply 执行，而是存入函数表供表达式调用
 */
struct FuncOperator : SceneOperator {
	std::string name;						// 函数名
	std::vector<std::string> param_names;	// 参数名列表
	CompiledFunc body;						// 函数体

	FuncOperator() : SceneOperator(OperatorKind::OP_FUNC) {}

	void apply(EvaluationContext& /*ctx*/) const override {
		// 函数通过函数表调用，不由 apply 执行
		// 可选，在此处注册函数表
	}
};

// ====================== VarDefOperator ========================

/**
 * @brief 变量定义算子，初始化全局变量
 */
struct VarDefOperator : SceneOperator {
	std::string var_name;		// 变量名
	Type var_type;				// 变量类型
	ValFunc initializer;		// 初始化表达式

	VarDefOperator() : SceneOperator(OperatorKind::OP_VARDEF) {}

	void apply(EvaluationContext& ctx) const override {
		Val val = initializer(ctx);
		detail::require_runtime_type(
			val,
			var_type,
			std::format("Global variable '{}'", var_name));
		ctx.scene.io_set(var_name, std::move(val));
	}
};

// ====================== ImportOperator ========================

/**
 * @brief 导入算子，验证宿主导入的变量是否存在且类型匹配
 */
struct ImportOperator : SceneOperator {
	std::string host_name;    // 宿主变量名
	std::string local_name;   // 本地别名
	Type var_type;            // 期望类型

	ImportOperator() : SceneOperator(OperatorKind::OP_IMPORT) {}

	void apply(EvaluationContext& ctx) const override {
		if (!ctx.scene.io_contains(local_name)) {
			throw PARuntimeError("Imported variable '" + local_name + "' not provided by host");
		}
		const auto& val = ctx.scene.io_value(local_name);
		detail::require_runtime_type(
			val,
			var_type,
			std::format("Imported variable '{}'", local_name));
	}
};

// ====================== ExportOperator ========================

/**
 * @brief 导出算子，将表达式结果存回宿主
 */
struct ExportOperator : SceneOperator {
	std::string host_name;    // 宿主导出名
	ValFunc expression;       // 导出表达式

	ExportOperator() : SceneOperator(OperatorKind::OP_EXPORT) {}

	void apply(EvaluationContext& ctx) const override {
		Val result = expression(ctx);
		ctx.scene.io_set("__export__" + host_name, std::move(result));
	}
};

} // namespace postanvil
