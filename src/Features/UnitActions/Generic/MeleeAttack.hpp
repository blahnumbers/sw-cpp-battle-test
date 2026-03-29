#pragma once

#include "Features/UnitActions/Generic/Attack.hpp"
#include "Features/UnitStats/Generic/UInt32Stat.hpp"
#include "Features/UnitTraits/UnitTraits.hpp"

#include <memory>

namespace sw::features::unit_actions::generic
{
	class MeleeAttack : public generic::Attack<unit_traits::ImmuneMelee, unit_traits::AppliesMeleeDebuff>
	{
	protected:
		MeleeAttack(std::shared_ptr<unit_stats::generic::UInt32Stat> stat) :
				generic::Attack<unit_traits::ImmuneMelee, unit_traits::AppliesMeleeDebuff>(stat, 1, 1)
		{}
	};
}
