#pragma once

#include "Core/ActionContext.hpp"
#include "Core/Unit.hpp"
#include "Features/UnitActions.hpp"
#include "Features/UnitTraits.hpp"
#include "IO/Commands/SpawnSwordsman.hpp"

#include <cstdint>

namespace sw::features::unit_types
{
	class Swordsman final : public core::Unit
	{
	private:
		uint32_t _strength;

	public:
		constexpr static const char* Name = "Swordsman";

		Swordsman(io::commands::SpawnSwordsman& command) :
				core::Unit(command.unitId, {command.x, command.y}, command.hp)
		{
			_strength = command.strength;

			_actions.push_back(std::make_unique<unit_actions::AttackMelee>(_strength));
			_actions.push_back(std::make_unique<unit_actions::March>(1));
		}
	};
}
