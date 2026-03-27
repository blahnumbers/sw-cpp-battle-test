#pragma once

#include "Core/ActionContext.hpp"
#include "Core/Unit.hpp"
#include "Features/UnitActions.hpp"
#include "Features/UnitTraits.hpp"
#include "IO/Commands/SpawnHunter.hpp"

#include <cstdint>

namespace sw::features::unit_types
{
	class Hunter final : public core::Unit
	{
	private:
		uint32_t _strength;
		uint32_t _agility;
		uint32_t _range;

	public:
		constexpr static const char* Name = "Hunter";

		Hunter(io::commands::SpawnHunter& command) :
				core::Unit(command.unitId, {command.x, command.y}, command.hp)
		{
			_strength = command.strength;
			_agility = command.agility;
			_range = command.range;

			_actions.push_back(std::make_unique<unit_actions::AttackMelee>(_strength));
			_actions.push_back(std::make_unique<unit_actions::AttackRanged>(_agility, _range));
			_actions.push_back(std::make_unique<unit_actions::March>(1));
		}
	};
}
