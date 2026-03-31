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

	uint32_t Map::getCellOwnerId(uint32_t x, uint32_t y) const
	{
		if (!isPositionValid(x, y))
		{
			throw std::invalid_argument("Specified position is out of map bounds");
		}
		uint32_t ownerId = constants::EMPTY_UNIT_ID;
		uint32_t pos[2] = {x, y};
		_occupancyTree.Search(
			pos,
			pos,
			[&ownerId](auto& rect, auto& unitId)
			{
				ownerId = unitId;
				return false;
			});
		return ownerId;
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

		uint32_t pos[2] = {x, y};
		if (occupyCell)
		{
			if (isOccupied(x, y))
			{
				throw std::invalid_argument("Unit placement error: grid cell is occupied");
			}
			_occupancyTree.Insert(pos, pos, unit.getId());
		}

		_unitsTree.Insert(pos, pos, unit.getId());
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
		uint32_t curPos[2] = {unitPosition.x, unitPosition.y};
		uint32_t newPos[2] = {x, y};
		// If they own current cell, first attempt to transfer ownership to target
		if (getCellOwnerId(unitPosition.x, unitPosition.y) == unitId)
		{
			if (getCellOwnerId(x, y) != constants::EMPTY_UNIT_ID)
			{
				// Cell is already occupied by someone
				return false;
			}
			_occupancyTree.Remove(curPos, curPos, unitId);
			_occupancyTree.Insert(newPos, newPos, unitId);
		}

		_unitsTree.Remove(curPos, curPos, unitId);
		_unitsTree.Insert(newPos, newPos, unitId);
		setPosition(unit, x, y);

		return true;
	}

	void Map::removeUnit(const generic::IPlaceable& unit)
	{
		auto& unitPosition = unit.getPosition();
		uint32_t pos[2] = {unitPosition.x, unitPosition.y};
		if (getCellOwnerId(unitPosition.x, unitPosition.y) == unit.getId())
		{
			_occupancyTree.Remove(pos, pos, unit.getId());
		}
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
