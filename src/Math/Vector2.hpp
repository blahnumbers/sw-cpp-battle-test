#pragma once

#include <algorithm>
#include <cstdint>
#include <functional>

namespace sw::math
{
	struct Vector2
	{
		uint32_t x;
		uint32_t y;

		bool operator==(const Vector2&) const = default;

		Vector2 operator+(const Vector2& other) const
		{
			return {x + other.x, y + other.y};
		}

		Vector2& operator+=(const Vector2& other)
		{
			x += other.x;
			y += other.y;
			return *this;
		}

		[[nodiscard]]
		uint32_t chebyshevDistance(uint32_t _x, uint32_t _y) const noexcept
		{
			uint32_t dx = x > _x ? x - _x : _x - x;
			uint32_t dy = y > _y ? y - _y : _y - y;
			return std::max(dx, dy);
		}

		[[nodiscard]]
		uint32_t chebyshevDistance(const Vector2& p) const noexcept
		{
			return chebyshevDistance(p.x, p.y);
		}
	};

	struct Vector2Hash
	{
		size_t operator()(const Vector2& v) const
		{
			return std::hash<uint32_t>{}(v.x) ^ (std::hash<uint32_t>{}(v.y) << 1);
		}
	};
}
