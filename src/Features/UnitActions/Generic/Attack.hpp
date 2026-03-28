#pragma once

#include "Core/ActionContext.hpp"
#include "Core/Generic/IUnitAction.hpp"
#include "Core/Map.hpp"
#include "Core/Unit.hpp"
#include "Core/UnitRegistry.hpp"
#include "Features/UnitStats/Generic/UInt32Stat.hpp"
#include "IO/Events/UnitAttacked.hpp"
#include "Utility/Random.hpp"

#include <cstdint>
#include <memory>
#include <stdexcept>

namespace sw::features::unit_actions::generic
{
	template <typename TImmunityTrait>
	class Attack : public core::generic::IUnitAction<core::Unit, core::ActionContext>
	{
	private:
		std::shared_ptr<unit_stats::generic::UInt32Stat> _damage;
		uint32_t _minRange;
		uint32_t _maxRange;

	protected:
		Attack(std::shared_ptr<unit_stats::generic::UInt32Stat> damage, uint32_t minRange, uint32_t maxRange) :
				_damage(damage),
				_minRange(minRange),
				_maxRange(maxRange)
		{}

	public:
		Attack() = delete;

		bool perform(core::Unit& unit, const core::ActionContext& ctx) override
		{
			auto targets = ctx.map.findInRange(unit.getPosition(), _minRange, _maxRange);
			std::erase_if(
				targets,
				[&ctx](const uint32_t id)
				{
					auto unit = ctx.units.get(id);
					if (unit == nullptr)
					{
						throw std::runtime_error("Attack error: invalid unit in range");
					}
					return unit->hasTrait<TImmunityTrait>();
				});

			if (targets.empty())
			{
				return false;
			}

			auto idx = utility::Random::range(0UL, targets.size() - 1UL);
			auto target = ctx.units.get(targets[idx]);
			auto targetHp = target->takeDamage(_damage->value);

			ctx.eventLog.log(
				ctx.tick, io::events::UnitAttacked{unit.getId(), target->getId(), _damage->value, targetHp});

			return true;
		}
	};
}
