#pragma once

#include "Core/Generic/IMap.hpp"
#include "Core/Generic/IPlaceable.hpp"
#include "Math/Vector2.hpp"

#include <cstdint>
#include <vector>

namespace sw::core
{
	class Map final : private generic::IMap
	{
	private:
		uint32_t _width;
		uint32_t _height;

		/// @note This only reflects whether each map cell is walkable
		std::vector<uint32_t> _occupancyGrid;

		/// @note This actually stores units' positional data
		std::vector<std::vector<uint32_t>> _unitPlacement;

		uint32_t getCellOwnerId(uint32_t x, uint32_t y) const;
		uint32_t getCellOwnerId(const math::Vector2& c) const;

	public:
		Map() = delete;
		Map(uint32_t w, uint32_t h);

		uint32_t getWidth() const noexcept
		{
			return _width;
		}

		uint32_t getHeight() const noexcept
		{
			return _height;
		}

		bool isPositionValid(uint32_t x, uint32_t y) const noexcept;
		bool isOccupied(uint32_t x, uint32_t y) const;
		bool isOccupied(const math::Vector2& c) const;

		void addUnit(generic::IPlaceable& unit, uint32_t x, uint32_t y, bool occupyCell);
		[[nodiscard]]
		bool moveUnit(generic::IPlaceable& unit, uint32_t x, uint32_t y);
		void removeUnit(const generic::IPlaceable& unit);

		std::vector<uint32_t> findInRange(const math::Vector2& position, uint32_t min, uint32_t max) const;
	};
}
