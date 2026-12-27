#pragma once

#include "error.hpp"

#include <bit>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace postanvil {

// 原图坐标，按行存储。传入的每个字节表示一个像素，构造后不再借用外部缓冲区。
class Mask {
public:
	Mask(std::uint32_t width, std::uint32_t height, std::span<const std::uint8_t> pixels)
		: m_width(width), m_height(height)
	{
		if (!width || !height || std::uint64_t(width) * height != pixels.size()) {
			throw PARuntimeError("Mask dimensions must match a non-empty pixel buffer");
		}
		m_bits.resize(1 + (pixels.size() - 1) / 64);
		for (std::size_t i = 0; i < pixels.size(); ++i) {
			if (pixels[i] > 1) throw PARuntimeError("Mask pixels must be binary (0 or 1)");
			if (!pixels[i]) continue;
			m_bits[i / 64] |= std::uint64_t{1} << (i % 64);
			++m_area;
			m_sum_x += i % width + 0.5;
			m_sum_y += i / width + 0.5;
		}
	}

	[[nodiscard]] std::uint32_t width() const noexcept { return m_width; }
	[[nodiscard]] std::uint32_t height() const noexcept { return m_height; }
	[[nodiscard]] std::size_t area() const noexcept { return m_area; }
	[[nodiscard]] double cx() const noexcept { return m_area ? m_sum_x / m_area : 0; }
	[[nodiscard]] double cy() const noexcept { return m_area ? m_sum_y / m_area : 0; }

	[[nodiscard]] bool at(double x, double y) const {
		if (!(x >= 0 && x < m_width && y >= 0 && y < m_height)) return false;
		const auto i = static_cast<std::size_t>(y) * m_width + static_cast<std::size_t>(x);
		return (m_bits[i / 64] >> (i % 64)) & 1;
	}

	[[nodiscard]] std::size_t intersection_area(const Mask& other) const {
		if (m_width != other.m_width || m_height != other.m_height) {
			throw PARuntimeError("Mask dimensions differ");
		}
		std::size_t count = 0;
		for (std::size_t i = 0; i < m_bits.size(); ++i) {
			count += std::popcount(m_bits[i] & other.m_bits[i]);
		}
		return count;
	}

	// 仅扫描新增的前景像素，同时更新面积和质心。
	void merge(const Mask& other) {
		if (m_width != other.m_width || m_height != other.m_height) {
			throw PARuntimeError("Mask dimensions differ");
		}
		for (std::size_t i = 0; i < m_bits.size(); ++i) {
			auto added = other.m_bits[i] & ~m_bits[i];
			m_bits[i] |= added;
			m_area += std::popcount(added);
			while (added) {
				const auto index = i * 64 + std::countr_zero(added);
				m_sum_x += index % m_width + 0.5;
				m_sum_y += index / m_width + 0.5;
				added &= added - 1;
			}
		}
	}

	[[nodiscard]] std::vector<std::uint8_t> pixels() const {
		std::vector<std::uint8_t> result(std::size_t(m_width) * m_height);
		for (std::size_t i = 0; i < result.size(); ++i) {
			result[i] = (m_bits[i / 64] >> (i % 64)) & 1;
		}
		return result;
	}

private:
	std::uint32_t m_width, m_height;
	std::vector<std::uint64_t> m_bits;
	std::size_t m_area = 0;
	double m_sum_x = 0, m_sum_y = 0;
};

} // namespace postanvil
