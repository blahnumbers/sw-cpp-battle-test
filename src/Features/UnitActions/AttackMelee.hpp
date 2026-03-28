#pragma once

#include "Core/ActionContext.hpp"
#include "Core/Generic/IUnitAction.hpp"
#include "Core/Map.hpp"
#include "Core/Unit.hpp"
#include "Core/UnitRegistry.hpp"
#include "Features/UnitTraits/UnitTraits.hpp"
#include "IO/Events/UnitAttacked.hpp"
#include "Utility/Random.hpp"

#include <cstdint>
#include <stdexcept>

namespace sw::features::unit_actions
{
	class AttackMelee final : public core::generic::IUnitAction<core::Unit, core::ActionContext>
	{
	private:
		uint32_t _damage;

	public:
		AttackMelee() = delete;

		AttackMelee(uint32_t damage) :
				_damage(damage)
		{}

		bool perform(core::Unit& unit, const core::ActionContext& ctx) override
		{
			auto targets = ctx.map.findInRange(unit.getPosition(), 1, 1);
			std::erase_if(
				targets,
				[&ctx](const uint32_t id)
				{
					auto unit = ctx.units.get(id);
					if (unit == nullptr)
					{
						throw std::runtime_error("AttackMelee error: invalid unit in range");
					}
					return unit->hasTrait<unit_traits::ImmuneMelee>();
				});

			if (targets.empty())
			{
				return false;
			}

			auto idx = utility::Random::range(0UL, targets.size() - 1UL);
			auto target = ctx.units.get(targets[idx]);
			auto targetHp = target->takeDamage(_damage);

			ctx.eventLog.log(ctx.tick, io::events::UnitAttacked{unit.getId(), target->getId(), _damage, targetHp});

			return true;
		}
	};
}
