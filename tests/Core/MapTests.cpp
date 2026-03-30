#include "Core/Generic/IPlaceable.hpp"
#include "Core/Map.hpp"
#include "Math/Vector2.hpp"

#include <cstdint>
#include <gtest/gtest.h>

TEST(MapTests, VerifyGenerator)
{
	sw::core::Map map(5, 5);
	ASSERT_EQ(map.getWidth(), 5);
	ASSERT_EQ(map.getHeight(), 5);
	ASSERT_EQ(map.isPositionValid(3, 2), true);
	ASSERT_EQ(map.isPositionValid(5, 0), false);
}

TEST(MapTests, VerifyUnitPlacement)
{
	class MockUnit : public sw::core::generic::IPlaceable
	{
	public:
		MockUnit(uint32_t id, sw::math::Vector2 pos) :
				sw::core::generic::IPlaceable(id, pos)
		{}
	};

	uint32_t mapSize = 5;
	sw::core::Map map(mapSize, mapSize);
	MockUnit unit(1, {0, 1});
	map.addUnit(unit, 2, 1, true);

	auto allUnits = map.findInRange({0, 0}, 0, mapSize);
	auto cellUnits = map.findInRange({2, 1}, 0, 0);

	ASSERT_EQ(map.isOccupied(2, 1), true);
	ASSERT_EQ(unit.getPosition().x == 2 && unit.getPosition().y == 1, true);
	ASSERT_EQ(allUnits.size(), 1);
	ASSERT_EQ(allUnits[0], unit.getId());
	ASSERT_EQ(cellUnits.size() == 1 && cellUnits[0] == unit.getId(), true);

	auto unitMoved = map.moveUnit(unit, 4, 1);
	ASSERT_EQ(unitMoved, true);

	allUnits = map.findInRange({0, 0}, 0, mapSize);
	cellUnits = map.findInRange({4, 1}, 0, 0);
	auto oldCellUnits = map.findInRange({2, 1}, 0, 0);

	ASSERT_EQ(map.isOccupied(2, 1), false);
	ASSERT_EQ(map.isOccupied(4, 1), true);
	ASSERT_EQ(unit.getPosition().x == 4 && unit.getPosition().y == 1, true);
	ASSERT_EQ(allUnits.size(), 1);
	ASSERT_EQ(allUnits[0], unit.getId());
	ASSERT_EQ(cellUnits.size() == 1 && cellUnits[0] == unit.getId(), true);
	ASSERT_EQ(oldCellUnits.empty(), true);

	map.removeUnit(unit);
	allUnits = map.findInRange({0, 0}, 0, mapSize);

	ASSERT_EQ(map.isOccupied(4, 1), false);
	ASSERT_EQ(allUnits.empty(), true);
}
