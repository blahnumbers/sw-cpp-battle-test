#pragma once

#include "Core/Unit.hpp"
#include "Features/UnitActions/UnitActions.hpp"
#include "Features/UnitStats/UnitStats.hpp"
#include "Features/UnitTraits/UnitTraits.hpp"
#include "IO/Commands/Commands.hpp"

namespace sw::features::unit_types
{
	class Swordsman final : public core::Unit
	{
	public:
		constexpr static const char* Name = "Swordsman";

		Swordsman(io::commands::SpawnSwordsman& command) :
				core::Unit(command.unitId, {command.x, command.y}, command.hp)
		{
			auto strength = _stats.emplace<unit_stats::Strength>(unit_stats::Strength{command.strength});
			auto distance = _stats.emplace<unit_stats::MarchDistance>(unit_stats::MarchDistance{1});

			_actions.push_back(std::make_unique<unit_actions::CrushingBlow>(strength));
			_actions.push_back(std::make_unique<unit_actions::March>(distance));
		}

		const char* typeName() const override
		{
			return Name;
		}
	};
}
