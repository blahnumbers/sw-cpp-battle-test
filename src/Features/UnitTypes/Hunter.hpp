#pragma once

#include "Core/Unit.hpp"
#include "Features/UnitActions/UnitActions.hpp"
#include "Features/UnitStats/UnitStats.hpp"
#include "Features/UnitTraits/UnitTraits.hpp"
#include "IO/Commands/Commands.hpp"

namespace sw::features::unit_types
{
	class Hunter final : public core::Unit
	{
	public:
		constexpr static const char* Name = "Hunter";

		Hunter(io::commands::SpawnHunter& command) :
				core::Unit(command.unitId, {command.x, command.y}, command.hp)
		{
			auto strength = _stats.emplace<unit_stats::Strength>(unit_stats::Strength{command.strength});
			auto agility = _stats.emplace<unit_stats::Agility>(unit_stats::Agility{command.agility});
			auto distance = _stats.emplace<unit_stats::MarchDistance>(unit_stats::MarchDistance{1});

			_actions.push_back(std::make_unique<unit_actions::RapidShot>(agility, command.range));
			_actions.push_back(std::make_unique<unit_actions::ShadowStrike>(strength));
			_actions.push_back(std::make_unique<unit_actions::March>(distance));
		}

		const char* typeName() const override
		{
			return Name;
		}
	};
}
