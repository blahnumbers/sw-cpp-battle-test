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

	void Map::insertMapNode(std::unique_ptr<MapUnitNode> node, const Vector2& cell)
	{
		auto& cellNode = _unitPlacement[cell];
		if (cellNode == nullptr)
		{
			cellNode = std::move(node);
		}
		else
		{
			cellNode->getTail()->next = std::move(node);
		}
	}

	std::unique_ptr<Map::MapUnitNode> Map::extractMapNode(uint32_t unitId, const Vector2& cell)
	{
		auto it = _unitPlacement.find(cell);
		if (it == _unitPlacement.end())
		{
			throw std::runtime_error("extractMapNode error: node is empty");
		}
		auto cellNode = &it->second;

		// quick check for tail - erase map entry and instantly return
		if ((*cellNode)->isTail() && (*cellNode)->id == unitId)
		{
			auto toExtract = std::move(*cellNode);
			_unitPlacement.erase(cell);
			return std::move(toExtract);
		}

		// not a tail - traverse the list to find our unit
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

		Vector2 pos{x, y};
		if (occupyCell)
		{
			if (isOccupied(pos))
			{
				throw std::invalid_argument("Unit placement error: grid cell is occupied");
			}
			_occupancyGrid[pos] = unit.getId();
		}

		insertMapNode(std::make_unique<MapUnitNode>(unit.getId()), pos);
		setPosition(unit, pos);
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
		auto cellNode = extractMapNode(unitId, unitPosition);
		insertMapNode(std::move(cellNode), pos);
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
		extractMapNode(unit.getId(), unitPosition);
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
				Vector2 pos{x, y};
				auto it = _unitPlacement.find(pos);
				if (it != _unitPlacement.end())
				{
					auto unitNode = &it->second;
					while (*unitNode != nullptr)
					{
						results.push_back((*unitNode)->id);
						unitNode = &(*unitNode)->next;
					}
				}
			}
		}
		return results;
	}
}
