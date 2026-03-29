#pragma once

#include "Core/Unit.hpp"
#include "Features/UnitActions/UnitActions.hpp"
#include "Features/UnitStats/UnitStats.hpp"
#include "Features/UnitTraits/ImmuneMelee.hpp"
#include "Features/UnitTraits/UnitTraits.hpp"
#include "IO/Commands/Commands.hpp"

namespace sw::features::unit_types
{
	class Raven final : public core::Unit
	{
	public:
		constexpr static const char* Name = "Raven";

		Raven(io::commands::SpawnRaven& command) :
				core::Unit(command.unitId, {command.x, command.y}, command.hp)
		{
			auto agility = _stats.emplace<unit_stats::Agility>(unit_stats::Agility{command.agility});
			auto distance = _stats.emplace<unit_stats::MarchDistance>(unit_stats::MarchDistance{2});

			_actions.push_back(std::make_unique<unit_actions::ClawStrike>(agility));
			_actions.push_back(std::make_unique<unit_actions::March>(distance));

			_traits.emplace<unit_traits::ImmuneMelee>(unit_traits::ImmuneMelee{});
			_traits.emplace<unit_traits::AppliesRangedDebuff>(unit_traits::AppliesRangedDebuff{1, 0});
		}

		const char* typeName() const override
		{
			return Name;
		}

		bool ownsCell() const override
		{
			return false;
		}
	};
}
