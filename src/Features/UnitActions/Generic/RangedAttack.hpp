#pragma once

#include "Features/UnitActions/Generic/Attack.hpp"
#include "Features/UnitStats/Generic/UInt32Stat.hpp"
#include "Features/UnitTraits/UnitTraits.hpp"

#include <memory>

namespace sw::features::unit_actions::generic
{
	class RangedAttack : public generic::Attack<unit_traits::ImmuneRanged, unit_traits::AppliesRangedDebuff>
	{
	protected:
		RangedAttack(std::shared_ptr<unit_stats::generic::UInt32Stat> stat, uint32_t minRange, uint32_t maxRange) :
				generic::Attack<unit_traits::ImmuneRanged, unit_traits::AppliesRangedDebuff>(stat, minRange, maxRange)
		{}
	};
}
