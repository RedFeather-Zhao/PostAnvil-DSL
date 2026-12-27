/**
 * @file   attribute_types.hpp
 * @brief  DSL 内置属性的编译期静态类型目录
 *
 * 本文件只描述哪些属性名具有确定的返回类型，不负责读取属性值。
 * 运行时读取仍由 Scene 和 Instance 负责，表达式编译器通过这里的目录
 * 为静态属性访问推导 Type；无法预先确定类型的动态属性返回 T_ANY。
 *
 * @author RedFeather-Zhao
 * @date   December 2026
 * @copyright Copyright (c) 2026 RedFeather-Zhao, All Rights Reserved.
 */
#pragma once

#include <optional>
#include <string_view>

#include "type.hpp"

namespace postanvil::attribute_types {

/**
 * @brief 实例内置属性的静态类型
 * @param prop - 已规范化为大写的属性名
 * @return 内置属性的确定类型；自定义属性返回 T_ANY
 */
[[nodiscard]]
constexpr Type instance_property(std::string_view prop) noexcept
{
	using enum Type;
	if (prop == "HAS_MASK") return T_BOOL;
	if (prop == "MASK_AREA" || prop == "MASK_AREAN" || prop == "MASK_CX"
		|| prop == "MASK_CY" || prop == "MASK_FILL") return T_NUM;
	if (prop == "CLS") {
		return T_STR;
	}
	if (prop == "CONF" || prop == "ID" || prop == "INDEX"
		|| prop == "W" || prop == "H" || prop == "X1" || prop == "Y1"
		|| prop == "X2" || prop == "Y2" || prop == "CX" || prop == "CY"
		|| prop == "AREA" || prop == "ASPECT"
		|| prop == "WN" || prop == "HN"
		|| prop == "X1N" || prop == "X2N" || prop == "Y1N" || prop == "Y2N"
		|| prop == "CXN" || prop == "CYN" || prop == "AREAN") {
		return T_NUM;
	}
	return T_ANY;
}

/**
 * @brief 类别内置属性的静态类型
 * @param prop - 已规范化为大写的属性名
 * @return COUNT 为 NUM；其他类别自定义属性返回 T_ANY
 */
[[nodiscard]]
constexpr Type class_property(std::string_view prop) noexcept
{
	if (prop == "COUNT") {
		return Type::T_NUM;
	}
	return Type::T_ANY;
}

/**
 * @brief 图像内置属性的静态类型
 * @param prop - 已规范化为大写的属性名
 * @return 已知图像属性的类型；未知属性返回 nullopt，可由编译期诊断
 */
[[nodiscard]]
constexpr std::optional<Type> image_property(std::string_view prop) noexcept
{
	using enum Type;
	if (prop == "W" || prop == "H" || prop == "AREA" || prop == "ASPECT") {
		return T_NUM;
	}
	if (prop == "PATH") {
		return T_STR;
	}
	return std::nullopt;
}

/**
 * @brief 通过已声明类型的对象变量读取属性时的静态类型
 * @param object_type - 变量的静态类型，支持 INST、STR 或动态 ANY
 * @param prop - 已规范化为大写的属性名
 * @return 对象类型已知时按实例或类别规则推导；动态对象返回 T_ANY
 */
[[nodiscard]]
constexpr Type object_property(Type object_type, std::string_view prop) noexcept
{
	if (type_strict_equal(object_type, Type::T_INST)) {
		return instance_property(prop);
	}
	if (type_strict_equal(object_type, Type::T_STR)) {
		return class_property(prop);
	}
	return Type::T_ANY;
}

} // namespace postanvil::attribute_types
