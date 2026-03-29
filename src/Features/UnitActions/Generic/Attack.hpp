#pragma once

#include "Core/ActionContext.hpp"
#include "Core/Generic/IUnitAction.hpp"
#include "Core/Map.hpp"
#include "Core/Unit.hpp"
#include "Core/UnitRegistry.hpp"
#include "Features/UnitStats/Generic/UInt32Stat.hpp"
#include "Features/UnitTraits/Generic/DebuffTrait.hpp"
#include "IO/Events/UnitAttacked.hpp"
#include "Utility/Random.hpp"

#include <cstdint>
#include <memory>
#include <stdexcept>

namespace sw::features::unit_actions::generic
{
	template <typename TImmunityTrait, unit_traits::generic::DebuffTrait TDebuffTrait>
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
			auto& unitPosition = unit.getPosition();
			// Keep min always at 1 to cover units that apply distance debuffs
			auto targets = ctx.map.findInRange(unitPosition, 1, _maxRange);
			std::erase_if(
				targets,
				[&ctx, &unitPosition, min = _minRange, max = _maxRange](const uint32_t id) mutable
				{
					auto target = ctx.units.get(id);
					if (target == nullptr)
					{
						throw std::runtime_error("Attack error: invalid unit in range");
					}
					if (target->hasTrait<TImmunityTrait>())
					{
						return true;
					}

					auto& debuffTrait = target->getTraitInfo<TDebuffTrait>();
					if (debuffTrait != nullptr && debuffTrait->distanceDecrease > 0)
					{
						auto debuff = debuffTrait->distanceDecrease;
						min = min < debuff ? 0 : min - debuff;
						max = max < debuff ? 0 : max - debuff;
					}
					auto distance = unitPosition.chebyshevDistance(target->getPosition());
					return distance < min || distance > max;
				});

			if (targets.empty())
			{
				return false;
			}

			auto idx = utility::Random::range(0UL, targets.size() - 1UL);
			auto target = ctx.units.get(targets[idx]);

			auto damageToDeal = _damage->value;
			auto& targetDebuffTrait = target->template getTraitInfo<TDebuffTrait>();
			if (targetDebuffTrait != nullptr && targetDebuffTrait->damageDecrease > 0)
			{
				damageToDeal = damageToDeal > targetDebuffTrait->damageDecrease
								   ? damageToDeal - targetDebuffTrait->damageDecrease
								   : 0;
			}
			auto targetHp = target->takeDamage(damageToDeal);

			ctx.eventLog.log(ctx.tick, io::events::UnitAttacked{unit.getId(), target->getId(), damageToDeal, targetHp});

			return true;
		}
	};
}
