/**
 * @file   instance.hpp
 * @brief  目标检测实例定义
 *
 * @author RedFeather-Zhao
 * @date   July 2026
 * @copyright Copyright (c) 2026 RedFeather-Zhao, All Rights Reserved.
 */

#pragma once

#include "mask.hpp"
#include "detail.hpp"
#include <memory>
#include "error.hpp"
#include "type.hpp"
#include "utils.hpp"

#include <algorithm>
#include <array>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace postanvil {

/**
 * @brief 目标检测实例
 * @details Instance 保存框、置信度、可选的不可变掩码和动态属性。
 *          类别属于 Scene 中的索引关系，不属于 Instance 本身。
 */
class Instance {
public:
	/**
	 * @brief 构造目标检测实例
	 *
	 * @param x		- 边界框左上角 x 坐标
	 * @param y		- 边界框左上角 y 坐标
	 * @param w		- 边界框宽度
	 * @param h		- 边界框高度
	 * @param conf	- 检测置信度
	 */
	Instance(double x, double y, double w, double h, double conf)
		: m_x1(x),
		  m_y1(y),
		  m_w(w),
		  m_h(h),
		  m_conf(conf)
	{
	}

	// ========================= 内置属性 ============================

	[[nodiscard]] double w()		const noexcept	{ return m_w; }
	[[nodiscard]] double h()		const noexcept	{ return m_h; }
	[[nodiscard]] double x1()		const noexcept	{ return m_x1; }
	[[nodiscard]] double y1()		const noexcept	{ return m_y1; }
	[[nodiscard]] double conf()		const noexcept	{ return m_conf; }
	[[nodiscard]] InstId id()		const noexcept	{ return m_id; }

	void set_w(double value)		noexcept		{ m_w = value; }
	void set_h(double value)		noexcept		{ m_h = value; }
	void set_x1(double value)		noexcept		{ m_x1 = value; }
	void set_y1(double value)		noexcept		{ m_y1 = value; }
	void set_conf(double value)		noexcept		{ m_conf = value; }

	// ========================= 衍生属性 ============================

	[[nodiscard]] double x2()		const noexcept	{ return m_x1 + m_w; }
	[[nodiscard]] double y2()		const noexcept	{ return m_y1 + m_h; }
	[[nodiscard]] double cx()		const noexcept	{ return m_x1 + m_w / 2.0; }
	[[nodiscard]] double cy()		const noexcept	{ return m_y1 + m_h / 2.0; }
	[[nodiscard]] double area()		const noexcept	{ return m_w * m_h; }
	[[nodiscard]] double aspect()	const noexcept	{ return m_h == 0.0 ? 0.0 : m_w / m_h; }

	[[nodiscard]] double wn(double image_width)		const noexcept	{ return w() / image_width; }
	[[nodiscard]] double hn(double image_height)	const noexcept	{ return h() / image_height; }
	[[nodiscard]] double x1n(double image_width)	const noexcept	{ return x1() / image_width; }
	[[nodiscard]] double x2n(double image_width)	const noexcept	{ return x2() / image_width; }
	[[nodiscard]] double y1n(double image_height)	const noexcept	{ return y1() / image_height; }
	[[nodiscard]] double y2n(double image_height)	const noexcept	{ return y2() / image_height; }
	[[nodiscard]] double cxn(double image_width)	const noexcept	{ return cx() / image_width; }
	[[nodiscard]] double cyn(double image_height)	const noexcept	{ return cy() / image_height; }

	[[nodiscard]] double arean(double image_width, double image_height) const noexcept {
		return area() / (image_width * image_height);
	}

	[[nodiscard]] const std::vector<InstId>& parents() const noexcept { return m_parents; }
	static bool is_builtin(std::string_view key) { return s_builtin_props.contains(key); }
	[[nodiscard]] bool has_prop(std::string_view key) const { return m_props.contains(key); }
	[[nodiscard]] bool has_mask() const noexcept { return bool(m_mask); }
	[[nodiscard]] const Mask& mask() const {
		if (!m_mask) throw PARuntimeError("Instance has no mask");
		return *m_mask;
	}

	// ======================== 动态属性 ============================

	/**
	 * @brief 设置实例属性
	 *
	 * @param name				- 属性名
	 * @param value				- 属性值
	 * @throws PARuntimeError	- 内置只读属性或值类型非法时抛出
	 */
	void set_prop(const std::string& name, Val value) {
		std::string normalized_name;
		const auto prop = utils::to_upper_if_needed(name, normalized_name);
		if (prop == "W")		{ set_w(value.as_num());	return; }
		if (prop == "H")		{ set_h(value.as_num());	return; }
		if (prop == "X1")		{ set_x1(value.as_num());	return; }
		if (prop == "Y1")		{ set_y1(value.as_num());	return; }
		if (prop == "CONF")		{ set_conf(value.as_num());	return; }

		if (s_builtin_props.contains(prop)) {
			throw PARuntimeError("Property '" + std::string(prop) + "' is a read-only built-in property");
		}
		m_props.insert_or_assign(std::string(prop), std::move(value));
	}

	/**
	 * @brief 获取动态属性
	 *
	 * @param name				- 属性名
	 * @return Val				- 属性值
	 * @throws PARuntimeError	- 属性不存在时抛出
	 */
	[[nodiscard]]
	Val get_prop(const std::string& name) const {
		std::string normalized_name;
		const auto prop = utils::to_upper_if_needed(name, normalized_name);
		if (const auto it = m_props.find(prop); it != m_props.end()) {
			return it->second;
		}
		throw PARuntimeError("Property '" + std::string(prop) + "' not found in instance");
	}

	/**
	 * @brief 删除动态属性
	 *
	 * @param name				- 属性名
	 * @throws PARuntimeError	- 属性不存在时抛出
	 */
	void del_prop(const std::string& name) {
		std::string normalized_name;
		const auto prop = utils::to_upper_if_needed(name, normalized_name);
		const auto it = m_props.find(prop);
		if (it == m_props.end()) {
			throw PARuntimeError("Property '" + std::string(prop) + "' not found in instance");
		}
		m_props.erase(it);
	}

private:

	friend class Scene;
	std::shared_ptr<const InstanceIdentity> m_creation;
	std::vector<InstId> m_parents;
	std::shared_ptr<const Mask> m_mask;
	void set_id(InstId id) noexcept {
		m_id = id;
	}
	InstId m_id = 0;			//< 实例 ID，由 Scene 统一分配

	double m_x1		= 0.0;			//< 左上角 x 坐标
	double m_y1		= 0.0;			//< 左上角 y 坐标
	double m_w		= 0.0;			//< 宽度
	double m_h		= 0.0;			//< 高度
	double m_conf	= 0.0;			//< 置信度

	detail::str_map<Val> m_props;	//< 动态属性集合

	//< 内置属性集合，方便判断是否为内置属性
	static inline const std::set<std::string_view> s_builtin_props{
		"HAS_MASK", "MASK_AREA", "MASK_AREAN", "MASK_CX", "MASK_CY", "MASK_FILL",
		"W", "H", "X1", "Y1", "CONF", "CLS", "ID", "INDEX",
		"X2", "Y2", "CX", "CY", "AREA", "ASPECT",
		"WN", "HN", "X1N", "X2N", "Y1N", "Y2N", "CXN", "CYN", "AREAN"
	};
};

using Instances = std::vector<Instance>;

} // namespace postanvil
