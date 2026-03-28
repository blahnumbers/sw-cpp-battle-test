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
	class AttackRanged final : public core::generic::IUnitAction<core::Unit, core::ActionContext>
	{
	private:
		uint32_t _damage;
		uint32_t _range;

	public:
		AttackRanged() = delete;

		AttackRanged(uint32_t damage, uint32_t range) :
				_damage(damage),
				_range(range)
		{}

		bool perform(core::Unit& unit, const core::ActionContext& ctx) override
		{
			auto targets = ctx.map.findInRange(unit.getPosition(), 2, _range);
			std::erase_if(
				targets,
				[&ctx](const uint32_t id)
				{
					auto unit = ctx.units.get(id);
					if (unit == nullptr)
					{
						throw std::runtime_error("AttackRanged error: invalid unit in range");
					}
					return unit->hasTrait<unit_traits::ImmuneRanged>();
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
