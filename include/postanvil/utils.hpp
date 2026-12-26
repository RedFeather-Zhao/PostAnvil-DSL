/**
 * @file   utils.hpp
 * @brief  提供字符串处理的通用工具函数
 *
 * @author RedFeather-Zhao
 * @date   July 2026
 * @copyright Copyright (c) 2026 RedFeather-Zhao, All Rights Reserved.
 */
#pragma once

#include <cctype>
#include <string>
#include <string_view>

namespace postanvil::utils {

/**
 * @brief 将字符串原地转换为大写
 * @param s 待转换的字符串
 */
inline void to_upper_inplace(std::string& s) {
	for (auto& ch : s) {
		ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
	}
}

/**
 * @brief 检查字符串是否含有 ASCII 小写字母
 */
[[nodiscard]]
inline bool has_lowercase(std::string_view s) noexcept {
	for (const char ch : s) {
		if (ch >= 'a' && ch <= 'z') {
			return true;
		}
	}
	return false;
}

/**
 * @brief 仅在需要时分配并返回大写字符串视图
 * @param s 输入字符串
 * @param storage 输入含小写时承接大写副本，必须比返回值存活更久
 */
[[nodiscard]]
inline std::string_view to_upper_if_needed(std::string_view s, std::string& storage) {
	if (!has_lowercase(s)) {
		return s;
	}
	storage.assign(s);
	to_upper_inplace(storage);
	return storage;
}

template <typename T>
concept HasGetTextFunc = requires(T t) {
	{ t.getText() } -> std::same_as<std::string>;
};

inline std::string get_upper_text(HasGetTextFunc auto* a) {
	std::string str = a->getText();
	to_upper_inplace(str);
	return str;
}

/**
 * @brief 去除字符串首尾的双引号
 * @param s 输入字符串
 * @return 去除引号后的字符串副本，若首尾不是双引号则返回原字符串
 */
inline std::string strip_quotes(const std::string& s) {
	if (s.size() >= 2 && s.front() == '"' && s.back() == '"') {
		return s.substr(1, s.size() - 2);
	}
	return s;
}



} // namespace postanvil::utils
