#include "Map.hpp"

#include "Core/Common.h"
#include "Core/Generic/IPlaceable.hpp"
#include "Math/Vector2.hpp"

#include <cstddef>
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
	}

	bool Map::isPositionValid(uint32_t x, uint32_t y) const noexcept
	{
		return x < _width && y < _height;
	}

	uint32_t Map::getCellOwnerId(const Vector2& cell) const
	{
		if (!isPositionValid(cell.x, cell.y))
		{
			throw std::invalid_argument("Specified position is out of map bounds");
		}
		auto it = _occupancyGrid.find(cell);
		if (it == _occupancyGrid.end())
		{
			return constants::EMPTY_UNIT_ID;
		}
		return it->second;
	}

	bool Map::isOccupied(const Vector2& cell) const
	{
		return getCellOwnerId(cell) != constants::EMPTY_UNIT_ID;
	}

	bool Map::isOccupied(uint32_t x, uint32_t y) const
	{
		return isOccupied({x, y});
	}

	void Map::addUnit(generic::IPlaceable& unit, uint32_t x, uint32_t y, bool occupyCell)
	{
		if (!isPositionValid(x, y))
		{
			throw std::invalid_argument("Specified position is out of map bounds");
		}

		if (occupyCell)
		{
			Vector2 pos{x, y};
			if (isOccupied(pos))
			{
				throw std::invalid_argument("Unit placement error: grid cell is occupied");
			}
			_occupancyGrid[pos] = unit.getId();
		}

		uint32_t pos[2] = {x, y};
		_unitsTree.Insert(pos, pos, unit.getId());
	}

	bool Map::moveUnit(generic::IPlaceable& unit, uint32_t x, uint32_t y)
	{
		if (!isPositionValid(x, y))
		{
			throw std::invalid_argument("Specified position is out of map bounds");
		}

		Vector2 pos{x, y};
		auto& unitPosition = unit.getPosition();
		if (unitPosition == pos)
		{
			// Target position is the same as unit's current position, no need to do anything
			return false;
		}

		auto unitId = unit.getId();
		// If they own current cell, first attempt to transfer ownership to target
		if (getCellOwnerId(unitPosition) == unitId)
		{
			if (getCellOwnerId(pos) != constants::EMPTY_UNIT_ID)
			{
				// Cell is already occupied by someone
				return false;
			}
			_occupancyGrid.erase(unitPosition);
			_occupancyGrid[pos] = unitId;
		}

		// Now update placement storage and sync unit position
		uint32_t curPos[2] = {unitPosition.x, unitPosition.y};
		uint32_t newPos[2] = {x, y};
		_unitsTree.Remove(curPos, curPos, unitId);
		_unitsTree.Insert(newPos, newPos, unitId);
		setPosition(unit, x, y);

		return true;
	}

	void Map::removeUnit(const generic::IPlaceable& unit)
	{
		auto& unitPosition = unit.getPosition();
		if (getCellOwnerId(unitPosition) == unit.getId())
		{
			_occupancyGrid.erase(unitPosition);
		}
		uint32_t pos[2] = {unitPosition.x, unitPosition.y};
		_unitsTree.Remove(pos, pos, unit.getId());
	}

	std::vector<uint32_t> Map::findInRange(const Vector2& position, uint32_t min, uint32_t max) const
	{
		if (max < min)
		{
			return std::vector<uint32_t>();
		}

		// Calculate boundaries without having to cast our values to signed integers
		uint32_t minPoint[2] = {position.x > max ? position.x - max : 0U, position.y > max ? position.y - max : 0U};
		uint32_t maxPoint[2]
			= {(_width - 1U - position.x > max) ? position.x + max : _width - 1U,
			   (_height - 1U - position.y > max) ? position.y + max : _height - 1U};

		std::vector<uint32_t> results;
		_unitsTree.Search(
			minPoint,
			maxPoint,
			[&results, &position, min = min](auto& rect, auto& unitId)
			{
				if (position.chebyshevDistance(rect.m_min[0], rect.m_min[1]) >= min)
				{
					results.push_back(unitId);
				}
				return true;
			});

		return results;
	}
}
