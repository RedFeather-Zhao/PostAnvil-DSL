/**
 * @file   runtime_check.hpp
 * @brief  DSL 运行期的实际类型契约检查
 *
 * @author RedFeather-Zhao
 * @date   December 2026
 * @copyright Copyright (c) 2026 RedFeather-Zhao, All Rights Reserved.
 */
#pragma once

#include <format>
#include <string_view>

#include "error.hpp"
#include "type.hpp"

namespace postanvil::detail {

/**
 * @brief 判断运行期实际类型是否满足声明类型
 * @details T_ANY 在运行期表示不限制实际类型；其他声明类型要求实际值精确匹配。
 *          运行期值 Val::type() 始终是具体类型，不会返回 T_ANY。
 */
[[nodiscard]]
constexpr bool runtime_type_matches(Type expected, Type actual) noexcept
{
	return type_strict_equal(expected, Type::T_ANY)
		|| type_strict_equal(expected, actual);
}

/**
 * @brief 检查值是否满足声明类型，不满足时抛出 PARuntimeError
 *
 * @param value			- 待检查的运行期值
 * @param expected		- 声明类型；T_ANY 接受任意实际类型
 * @param subject		- 错误信息中的被检查对象，例如 "Argument 1 of function 'F'"
 */
inline void require_runtime_type(
	const Val& value,
	Type expected,
	std::string_view subject)
{
	if (runtime_type_matches(expected, value.type())) {
		return;
	}

	throw PARuntimeError(std::format(
		"{} type mismatch: expected {}, got {}",
		subject,
		type_name(expected),
		type_name(value.type())));
}

/**
 * @brief 读取布尔值，要求运行期实际类型就是 BOOL
 * @details DSL 布尔上下文不使用 Val::as_bool() 的数值真值转换；NUM 与 BOOL 是
 *          静态类型系统中的两种独立类型，ANY 也不能绕过这一区分。
 */
[[nodiscard]]
inline bool require_runtime_bool(const Val& value, std::string_view subject)
{
	require_runtime_type(value, Type::T_BOOL, subject);
	return value.as_bool();
}

} // namespace postanvil::detail
