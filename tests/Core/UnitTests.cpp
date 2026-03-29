#include "UnitTests.hpp"

#include "Core/UnitRegistry.hpp"
#include "Math/Vector2.hpp"

#include <climits>
#include <gtest/gtest.h>
#include <memory>
#include <stdexcept>

using namespace sw::core::tests;

TEST(UnitTests, VerifyBase)
{
	auto unit = std::make_unique<MockUnit>(1, sw::math::Vector2{2, 3}, 3);

	ASSERT_EQ(unit->getId() == 1, true);
	ASSERT_EQ(unit->getPosition().x == 2, true);
	ASSERT_EQ(unit->getPosition().y == 3, true);
	ASSERT_EQ(unit->getHealth() == 3, true);
	ASSERT_EQ(unit->getMaxHealth() == unit->getHealth(), true);
	ASSERT_EQ(unit->getMarchTarget() == unit->getPosition(), true);

	unit->setMarchTarget(4, 4);
	ASSERT_EQ((unit->getMarchTarget() == sw::math::Vector2{4, 4}), true);

	// Unit class on its own has no guards on id uniqueness!
	auto unitWithTrait = std::make_unique<MockUnitWithTrait>(unit->getId(), sw::math::Vector2{1, 0});

	ASSERT_EQ(unitWithTrait->getId() == unit->getId(), true);
	ASSERT_EQ(unit->hasTrait<MockTrait1>(), false);
	ASSERT_EQ(unitWithTrait->hasTrait<MockTrait1>(), true);
	ASSERT_EQ(unitWithTrait->hasTrait<MockTrait2>(), false);

	unit->takeDamage(1);
	ASSERT_EQ(unit->getHealth() == 2, true);

	unit->takeDamage(UINT_MAX);
	ASSERT_EQ(unit->getHealth() == 0, true);

	unit->restoreHealth(2);
	ASSERT_EQ(unit->getHealth() == 2, true);

	unit->restoreHealth(UINT_MAX - 1);
	ASSERT_EQ(unit->getHealth() == 3, true);
}

TEST(UnitTests, VerifyRegistry)
{
	sw::core::UnitRegistry registry;
	registry.add(std::make_unique<MockUnit>(1, sw::math::Vector2{0, 0}));

	ASSERT_EQ(registry.get(1) != nullptr, true);
	ASSERT_EQ(registry.get(2) == nullptr, true);

	registry.add(std::make_unique<MockUnit>(3, sw::math::Vector2{1, 1}));

	ASSERT_EQ(registry.get(3) != nullptr, true);
	ASSERT_EQ((registry.get(3)->getPosition() == sw::math::Vector2{1, 1}), true);

	bool duplicateThrows = false;
	try
	{
		registry.add(std::make_unique<MockUnit>(1, sw::math::Vector2{3, 3}));
	}
	catch (const std::invalid_argument& e)
	{
		duplicateThrows = true;
	}
	ASSERT_EQ(duplicateThrows, true);

	registry.add(std::make_unique<MockUnit>(2, sw::math::Vector2{1, 1}));

	std::deque<uint32_t> expectedOrder{1, 3, 2};
	registry.executeOrdered(
		[&expectedOrder](auto u)
		{
			if (u->getId() == expectedOrder.front())
			{
				expectedOrder.pop_front();
			}
		});
	ASSERT_EQ(expectedOrder.empty(), true);

	auto unitsAtPosition = registry.query([](auto& u) { return u.getPosition() == sw::math::Vector2{1, 1}; });
	ASSERT_EQ(unitsAtPosition.size() == 2, true);
	ASSERT_EQ(unitsAtPosition[0]->getId() > 1 && unitsAtPosition[1]->getId() > 1, true);

	ASSERT_EQ(registry.getCount() == 3, true);
	registry.remove(3);

	ASSERT_EQ(registry.getCount() == 2, true);
	ASSERT_EQ(registry.get(3) == nullptr, true);
}
