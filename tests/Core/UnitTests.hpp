#pragma once

#include "Core/Unit.hpp"

#include <memory>

namespace sw::core::tests
{
	class MockUnit final : public Unit
	{
	public:
		MockUnit(uint32_t id, sw::math::Vector2 pos, uint32_t hp = 0) :
				sw::core::Unit(id, pos, hp)
		{}
	};

	struct MockTrait1
	{};

	struct MockTrait2
	{};

	class MockUnitWithTrait final : public sw::core::Unit
	{
	public:
		MockUnitWithTrait(uint32_t id, sw::math::Vector2 pos, uint32_t hp = 0) :
				sw::core::Unit(id, pos, hp)
		{
			_traits.add(std::make_shared<MockTrait1>());
		}
	};
}
