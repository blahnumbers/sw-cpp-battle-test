#include "Map.hpp"

#include "Core/Common.h"
#include "Core/Generic/IPlaceable.hpp"
#include "Math/Vector2.hpp"

#include <cstddef>
#include <cstdint>
#include <memory>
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
		_totalCells = static_cast<uint64_t>(w) * static_cast<uint64_t>(h);
		_occupancyGrid = std::vector<uint32_t>(_totalCells, 0);
		_unitPlacement = std::vector<std::unique_ptr<MapUnitNode>>(_totalCells);
	}

	bool Map::isIndexValid(uint64_t index) const noexcept
	{
		return index < _totalCells;
	}

	bool Map::isPositionValid(uint32_t x, uint32_t y) const noexcept
	{
		return x < _width && y < _height;
	}

	uint32_t Map::getCellOwnerId(uint64_t index) const
	{
		if (!isIndexValid(index))
		{
			throw std::invalid_argument("Specified position is out of map bounds");
		}
		return _occupancyGrid[index];
	}

	bool Map::isOccupied(uint64_t index) const
	{
		return getCellOwnerId(index) != constants::EMPTY_UNIT_ID;
	}

	bool Map::isOccupied(uint32_t x, uint32_t y) const
	{
		return isOccupied(getIndex(x, y));
	}

	bool Map::isOccupied(const Vector2& c) const
	{
		return isOccupied(c.x, c.y);
	}

	uint64_t Map::getIndex(uint32_t x, uint32_t y) const
	{
		return static_cast<uint64_t>(y) * static_cast<uint64_t>(_width) + static_cast<uint64_t>(x);
	}

	void Map::insertMapNode(std::unique_ptr<MapUnitNode> node, uint64_t index)
	{
		auto& cellNode = _unitPlacement[index];
		if (cellNode == nullptr)
		{
			cellNode = std::move(node);
		}
		else
		{
			cellNode->getTail()->next = std::move(node);
		}
	}

	std::unique_ptr<Map::MapUnitNode> Map::extractMapNode(uint32_t unitId, uint64_t index)
	{
		auto cellNode = &_unitPlacement[index];
		while (*cellNode != nullptr)
		{
			if ((*cellNode)->id == unitId)
			{
				auto toExtract = std::move(*cellNode);
				*cellNode = std::move(toExtract->next);
				return std::move(toExtract);
			}
			cellNode = &(*cellNode)->next;
		}
		throw std::runtime_error("extractMapNode error: unit not found at location");
	}

	void Map::addUnit(generic::IPlaceable& unit, uint32_t x, uint32_t y, bool occupyCell)
	{
		if (!isPositionValid(x, y))
		{
			throw std::invalid_argument("Specified position is out of map bounds");
		}

		uint64_t index = getIndex(x, y);
		if (occupyCell)
		{
			if (isOccupied(index))
			{
				throw std::invalid_argument("Unit placement error: grid cell is occupied");
			}
			_occupancyGrid[index] = unit.getId();
		}

		insertMapNode(std::make_unique<MapUnitNode>(unit.getId()), index);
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
		uint64_t index = getIndex(unitPosition.x, unitPosition.y);
		uint64_t newIndex = getIndex(x, y);
		// If they own current cell, first attempt to transfer ownership to target
		if (getCellOwnerId(index) == unitId)
		{
			if (getCellOwnerId(newIndex) != constants::EMPTY_UNIT_ID)
			{
				// Cell is already occupied by someone
				return false;
			}
			_occupancyGrid[index] = constants::EMPTY_UNIT_ID;
			_occupancyGrid[newIndex] = unitId;
		}

		// Now update placement storage and sync unit position
		auto cellNode = extractMapNode(unitId, index);
		insertMapNode(std::move(cellNode), newIndex);
		setPosition(unit, x, y);

		return true;
	}

	void Map::removeUnit(const generic::IPlaceable& unit)
	{
		auto& unitPosition = unit.getPosition();
		uint64_t index = getIndex(unitPosition.x, unitPosition.y);
		if (getCellOwnerId(index) == unit.getId())
		{
			_occupancyGrid[index] = constants::EMPTY_UNIT_ID;
		}
		extractMapNode(unit.getId(), index);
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
				int64_t index = getIndex(x, y);
				auto unitNode = &_unitPlacement[index];
				while (*unitNode != nullptr)
				{
					results.push_back((*unitNode)->id);
					unitNode = &(*unitNode)->next;
				}
			}
		}
		return results;
	}
}
