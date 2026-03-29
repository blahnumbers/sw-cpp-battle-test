#include "Map.hpp"

#include "Core/Common.h"
#include "Core/Generic/IPlaceable.hpp"
#include "Math/Vector2.hpp"

#include <cstdint>
#include <stdexcept>
#include <vector>

namespace sw::core
{
	using namespace sw::math;

	Map::Map(uint32_t w, uint32_t h) :
			_width(w),
			_height(h)
	{
		if (w == 0U || h == 0U)
		{
			throw std::invalid_argument("Map dimensions must be positive");
		}
		_occupancyGrid = std::vector<uint32_t>(h * w, 0);
		_unitPlacement = std::vector<std::vector<uint32_t>>(w * h);
	}

	bool Map::isPositionValid(uint32_t x, uint32_t y) const noexcept
	{
		return x < _width && y < _height;
	}

	uint32_t Map::getCellOwnerId(uint32_t x, uint32_t y) const
	{
		if (!isPositionValid(x, y))
		{
			throw std::invalid_argument("Specified position is out of map bounds");
		}
		return _occupancyGrid[y * _width + x];
	}

	uint32_t Map::getCellOwnerId(const Vector2& c) const
	{
		return getCellOwnerId(c.x, c.y);
	}

	bool Map::isOccupied(uint32_t x, uint32_t y) const
	{
		return getCellOwnerId(x, y) != constants::EMPTY_UNIT_ID;
	}

	bool Map::isOccupied(const Vector2& c) const
	{
		return isOccupied(c.x, c.y);
	}

	void Map::addUnit(generic::IPlaceable& unit, uint32_t x, uint32_t y, bool occupyCell)
	{
		if (!isPositionValid(x, y))
		{
			throw std::invalid_argument("Specified position is out of map bounds");
		}
		if (occupyCell)
		{
			if (isOccupied(x, y))
			{
				throw std::invalid_argument("Unit placement error: grid cell is occupied");
			}
			_occupancyGrid[y * _width + x] = unit.getId();
		}
		_unitPlacement[y * _width + x].push_back(unit.getId());
		setPosition(unit, x, y);
	}

	bool Map::moveUnit(generic::IPlaceable& unit, uint32_t x, uint32_t y)
	{
		if (!isPositionValid(x, y))
		{
			throw std::invalid_argument("Specified position is out of map bounds");
		}

		auto& unitPosition = unit.getPosition();
		if (unitPosition.x == x && unitPosition.y == y)
		{
			// Target position is the same as unit's current position, no need to do anything
			return false;
		}

		auto unitId = unit.getId();
		// If they own current cell, first attempt to transfer ownership to target
		if (getCellOwnerId(unitPosition) == unitId)
		{
			if (getCellOwnerId(x, y) != constants::EMPTY_UNIT_ID)
			{
				// Cell is already occupied by someone
				return false;
			}
			_occupancyGrid[unitPosition.y * _width + unitPosition.x] = constants::EMPTY_UNIT_ID;
			_occupancyGrid[y * _width + x] = unitId;
		}

		// Now update placement storage and sync unit position
		std::erase(_unitPlacement[unitPosition.y * _width + unitPosition.x], unitId);
		_unitPlacement[y * _width + x].push_back(unitId);
		setPosition(unit, x, y);

		return true;
	}

	void Map::removeUnit(const generic::IPlaceable& unit)
	{
		auto& unitPosition = unit.getPosition();
		if (getCellOwnerId(unitPosition) == unit.getId())
		{
			_occupancyGrid[unitPosition.y * _width + unitPosition.x] = constants::EMPTY_UNIT_ID;
		}
		std::erase(_unitPlacement[unitPosition.y * _width + unitPosition.x], unit.getId());
	}

	std::vector<uint32_t> Map::findInRange(const Vector2& position, uint32_t min, uint32_t max) const
	{
		// Calculate boundaries without having to cast our values to signed integers
		uint32_t minX = position.x > max ? position.x - max : 0U;
		uint32_t minY = position.y > max ? position.y - max : 0U;
		uint32_t maxX = (_width - 1U - position.x > max) ? position.x + max : _width - 1U;
		uint32_t maxY = (_height - 1U - position.y > max) ? position.y + max : _height - 1U;

		std::vector<uint32_t> results;
		for (auto y = minY; y <= maxY; ++y)
		{
			for (auto x = minX; x <= maxX; ++x)
			{
				if (position.chebyshevDistance({x, y}) < min)
				{
					continue;
				}
				auto& cellUnits = _unitPlacement[y * _width + x];
				results.insert(results.end(), cellUnits.begin(), cellUnits.end());
			}
		}
		return results;
	}
}
