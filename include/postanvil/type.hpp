/**
 * @file   type.hpp
 * @brief  PostAnvil 类型系统、值类型及表达式闭包定义
 *
 * @author RedFeather-Zhao
 * @date   July 2026
 * @copyright Copyright (c) 2026 RedFeather-Zhao, All Rights Reserved.
 */

#pragma once

#include <functional>
#include <compare>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <variant>

#include "error.hpp"

namespace postanvil {

class Instance;
class Scene;
struct SceneIdentity;
struct InstanceIdentity final {};

using InstId = std::size_t;

/**
 * @brief Scene 内实例的轻量句柄
 * @details scene_identity 标识句柄所属的 Scene 谱系；深拷贝和求值副本共享同一标识。
 *          creation 区分同一谱系的分支中独立创建的同号实例。
 *          id 用于定位实例；cls_name 表示本次访问的类别上下文。按 ID 查询的句柄没有 cls_name。
 *          没有 scene_identity 的句柄是由宿主手工构造的未绑定句柄。
 */
struct InstanceHandle {
	InstId id = 0;
	std::optional<std::string> cls_name;
	std::shared_ptr<const SceneIdentity> scene_identity;
	std::shared_ptr<const InstanceIdentity> creation;

	[[nodiscard]]
	explicit operator bool() const noexcept {
		return id != 0;
	}

	bool operator==(const InstanceHandle& other) const noexcept {
		return id == other.id && scene_identity == other.scene_identity && creation == other.creation;
	}
};

/**
 * @brief DSL 编译期类型掩码枚举，描述表达式值类型
 * @details 采用位掩码设计，单值互斥；T_ANY 万能兼容，T_ERROR 代表类型不匹配
 * @note 前缀 T_ 规避 Windows SDK 全局宏 STR / BOOL / NUM 命名冲突
 */
enum class Type : std::uint32_t
{
	T_ERROR	= 0b0000'0000'0000'0000,	// 类型不匹配、运算非法
	T_ANY	= 0b1111'1111'1111'1111,	// 任意类型万能匹配

	// 基础原子类型，互不兼容

	T_NUM	= 0b0000'0000'0000'0001,
	T_STR	= 0b0000'0000'0000'0010,
	T_BOOL	= 0b0000'0000'0000'0100,
	T_INST	= 0b0000'0000'0000'1000,
	T_HISTORY = 0b0000'0000'0001'0000, // 仅编译期的循环记录，不能存入 Val
};

/**
 * @brief 类型掩码合并运算符 &，实现类型兼容推导规则
 * 
 * @param lhs 左操作数类型
 * @param rhs 右操作数类型
 * @return 合并后最终推导类型 Type
 *
 * 规则定义：
 * 1. 任意一方为 T_ERROR				→ T_ERROR；
 * 2. 两方都是 T_ANY					→ T_ANY；
 * 3. 一方 T_ANY、另一方具体类型		→ 返回具体类型；
 * 4. 两方为同一种具体类型			→ 返回该类型；
 * 5. 两方为互不相同的具体类型			→ T_ERROR；
 */
[[nodiscard]]
constexpr Type operator&(Type lhs, Type rhs) {
	return static_cast<Type>(
		static_cast<std::underlying_type_t<Type>>(lhs) &
		static_cast<std::underlying_type_t<Type>>(rhs)
	);
}

/**
 * @brief 判断两个类型是否严格相等（忽略ANY万能匹配）
 * @param lhs 类型A
 * @param rhs 类型B
 * @return 完全一致返回true
 */
[[nodiscard]]
constexpr bool type_strict_equal(Type lhs, Type rhs)
{
	return lhs == rhs;
}

/**
 * @brief 判断是否为合法具体值类型（排除 ANY/ERROR）
 * @param t 待检测类型
 * @return true：NUM/STR/BOOL/INST 其中之一
 */
[[nodiscard]]
constexpr bool is_primitive_type(Type t)
{
	return t == Type::T_NUM || t == Type::T_STR || t == Type::T_BOOL || t == Type::T_INST;
}

/**
 * @brief 判断两个类型是否兼容可运算
 * @param lhs 类型A
 * @param rhs 类型B
 * @return true：兼容；false：类型冲突/错误
 * @note 具体类型必须严格相等；ANY 与任意非错误类型兼容；ERROR 与任何类型均不兼容
 */
[[nodiscard]]
constexpr bool type_compatible(Type lhs, Type rhs)
{
	return !type_strict_equal(lhs & rhs, Type::T_ERROR);
}

/**
 * @brief 获取类型枚举对应的可读名称字符串
 * @param t 目标类型枚举值
 * @return 静态常量C字符串，无需释放
 */
[[nodiscard]]
inline const char* type_name(Type t)
{
	using enum postanvil::Type;
	switch (t)
	{
	case T_NUM:     return "NUM";
	case T_STR:     return "STR";
	case T_BOOL:    return "BOOL";
	case T_INST:    return "INST";
	case T_ANY:     return "ANY";
	case T_ERROR:   return "ERROR";
	case T_HISTORY: return "HISTORY";
	default:        return "UNKNOWN_TYPE";
	}
}

/**
 * @brief 规则类型枚举，区分 DSL 规则块
 */
enum class RuleKind {
	FILTER,
	ATTR,
	GROUP,
	APPEND,
	SORT,
	FUNC,
	SELECT,
};

template<typename T>
concept ValAllowedType = std::is_same_v<std::decay_t<T>, double>
					  || std::is_same_v<std::decay_t<T>, bool>
					  || std::is_same_v<std::decay_t<T>, std::string>
					  || std::is_same_v<std::decay_t<T>, InstanceHandle>
					  || std::is_same_v<std::decay_t<T>, const char*>;

/**
 * @brief 运行时多态值，可承载数值、字符串、布尔或实例句柄
 * @details 提供类型查询和安全转换方法，类型不匹配时抛出 PARuntimeError
 */
struct Val {

	std::variant<double, std::string, bool, InstanceHandle> data;

	Val() : data(0.0) {}

	template<ValAllowedType T>
	Val(T&& arg) noexcept(std::is_nothrow_constructible_v<decltype(data), T>)
		: data(std::forward<T>(arg))
	{}

	std::partial_ordering operator<=>(const Val& other) const {
		if (!type_strict_equal(type(), other.type())) {
			throw PARuntimeError("Cannot compare values of different types: " +
				std::string(type_name(type())) + " vs " +
				std::string(type_name(other.type())));
		}

		switch (type()) {
		using enum postanvil::Type;
		case T_NUM: {
			constexpr double eps = 1e-6;
			double a = as_num();
			double b = other.as_num();
			if (std::isnan(a) || std::isnan(b)) {
				throw PARuntimeError("Cannot compare NaN");
			}
			if (a == b) {
				return std::partial_ordering::equivalent;
			}
			double diff = a - b;
			if (std::abs(diff) < eps) {
				return std::partial_ordering::equivalent;
			}
			if (diff < 0) {
				return std::partial_ordering::less;
			}
			return std::partial_ordering::greater;
		}
		case T_BOOL:
			return as_bool() <=> other.as_bool();
		case T_STR:
			return as_str() <=> other.as_str();
		case T_INST:
			throw PARuntimeError("INST values cannot be compared directly");
		default:
			throw PARuntimeError("Unknown type");
		}
	}

	bool operator==(const Val& other) const {
		return (*this <=> other) == 0;
	}

	friend Val operator+(const Val& lhs, const Val& rhs) {
		if (!type_strict_equal(lhs.type(), rhs.type())) {
			throw PARuntimeError("Cannot add values of different types");
		}
		if (type_strict_equal(lhs.type(), Type::T_BOOL) ||
			type_strict_equal(rhs.type(), Type::T_BOOL)) {
			throw PARuntimeError("Cannot add values of boolean type");
		}

		return std::visit(
			[](const auto& a, const auto& b) -> Val {
				using A = std::decay_t<decltype(a)>;
				using B = std::decay_t<decltype(b)>;
				if constexpr (std::is_same_v<A, double> && std::is_same_v<B, double>) {
					return a + b;
				}
				else if constexpr (
					std::is_same_v<A, std::string>
					&& std::is_same_v<B, std::string>)
				{
					return a + b;
				}
				else {
					throw PARuntimeError("Unsupported addition types");
				}
			},
			lhs.data, rhs.data
		);
	}

	friend Val operator-(const Val& lhs, const Val& rhs) {
		if (!type_strict_equal(lhs.type(), rhs.type()) ||
			!type_strict_equal(lhs.type(), Type::T_NUM)) {
			throw PARuntimeError("Subtraction requires NUM operands of the same type");
		}
		return lhs.as_num() - rhs.as_num();
	}

	friend Val operator*(const Val& lhs, const Val& rhs) {
		if (!type_strict_equal(lhs.type(), rhs.type()) ||
			!type_strict_equal(lhs.type(), Type::T_NUM)) {
			throw PARuntimeError("Multiplication requires NUM operands of the same type");
		}
		return lhs.as_num() * rhs.as_num();
	}

	friend Val operator/(const Val& lhs, const Val& rhs) {
		if (!type_strict_equal(lhs.type(), rhs.type()) ||
			!type_strict_equal(lhs.type(), Type::T_NUM)) {
			throw PARuntimeError("Division requires NUM operands of the same type");
		}
		double b = rhs.as_num();
		return b != 0.0 ? lhs.as_num() / b : 0.0;
	}

	/**
	 * @brief 获取当前值的数据类型
	 *
	 * @return Type 枚举值
	 */
	Type type() const {
		using enum postanvil::Type;
		if (std::holds_alternative<double>(data))			return T_NUM;
		if (std::holds_alternative<std::string>(data))		return T_STR;
		if (std::holds_alternative<bool>(data))				return T_BOOL;
		if (std::holds_alternative<InstanceHandle>(data))	return T_INST;
		return T_ERROR;
	}

	/**
	 * @brief 转换为数值类型
	 *
	 * @return double 值
	 * @throws PARuntimeError 当前值非数值类型时抛出
	 */
	double as_num() const {
		if (const auto* value = std::get_if<double>(&data)) {
			return *value;
		}

		throw PARuntimeError("Expected NUM, got " + std::string(type_name(type())));
	}

	/**
	 * @brief 转换为字符串类型
	 * @return std::string 副本
	 * @throws PARuntimeError 当前值非字符串类型时抛出
	 */
	std::string as_str() const {
		if (const auto* value = std::get_if<std::string>(&data)) {
			return *value;
		}

		throw PARuntimeError("Expected STR, got " + std::string(type_name(type())));
	}

	/**
	 * @brief 转换为布尔类型
	 *
	 * @return bool 值
	 * @details 若当前为数值，按非零为真进行转换；若当前为字符串则抛出异常
	 * @throws PARuntimeError 当前值非数值且非布尔类型时抛出
	 */
	bool as_bool() const {
		if (const auto* value = std::get_if<bool>(&data)) {
			return *value;
		}
		if (const auto* number = std::get_if<double>(&data)) {
			return *number != 0.0;
		}

		throw PARuntimeError("Expected BOOL, got " + std::string(type_name(type())));
	}

	/**
	 * @brief 获取实例句柄
	 *
	 * @return const InstanceHandle&	- 实例句柄
	 * @throws PARuntimeError			- 当前值不是 INST 时抛出
	 */
	const InstanceHandle& as_inst() const {
		if (const auto* handle = std::get_if<InstanceHandle>(&data)) {
			return *handle;
		}

		throw PARuntimeError("Expected INST, got " + std::string(type_name(type())));
	}
};


struct EvaluationContext;	// 评估环境前向声明

/**
 * @brief 带类型的表达式闭包函数类型
 *
 * @param ctx 当前评估上下文
 * @return 表达式求值结果
 */
using ValFunc = std::function<Val(EvaluationContext&)>;

/**
 * @brief 类型化表达式，包含求值函数及其返回类型
 */
struct TypedExpr {
	ValFunc func;
	Type type;
};

using NumFunc		= std::function<double		(EvaluationContext&)>;
using BoolFunc		= std::function<bool		(EvaluationContext&)>;
using StrFunc		= std::function<std::string	(EvaluationContext&)>;

using StatementFunc	= std::function<void		(EvaluationContext&)>;



} // namespace postanvil
