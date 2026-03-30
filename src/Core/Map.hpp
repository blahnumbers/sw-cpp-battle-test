#pragma once

#include "Core/Generic/IMap.hpp"
#include "Core/Generic/IPlaceable.hpp"
#include "Math/Vector2.hpp"

#include <cstdint>
#include <memory>
#include <vector>

namespace sw::core
{
	class Map final : private generic::IMap
	{
	private:
		// Basic singly linked list node setup for units
		struct MapUnitNode
		{
			uint32_t id;
			std::unique_ptr<MapUnitNode> next;

			MapUnitNode() = delete;

			MapUnitNode(uint32_t id) :
					id(id),
					next(nullptr)
			{}

			MapUnitNode* getTail()
			{
				auto tail = this;
				while (tail->next != nullptr)
				{
					tail = tail->next.get();
				}
				return tail;
			}
		};

		uint32_t _width;
		uint32_t _height;
		uint64_t _totalCells;

		// This only reflects whether each map cell is walkable
		std::vector<uint32_t> _occupancyGrid;

		// This actually stores units' positional data
		std::vector<std::unique_ptr<MapUnitNode>> _unitPlacement;

		bool isIndexValid(uint64_t index) const noexcept;

		uint32_t getCellOwnerId(uint64_t index) const;

		// Keep this one private, no need to expose it to users
		bool isOccupied(uint64_t index) const;

		uint64_t getIndex(uint32_t x, uint32_t y) const;
		void insertMapNode(std::unique_ptr<MapUnitNode>, uint64_t index);
		std::unique_ptr<MapUnitNode> extractMapNode(uint32_t unitId, uint64_t index);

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
