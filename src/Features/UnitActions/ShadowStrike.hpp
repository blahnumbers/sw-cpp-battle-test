#pragma once

#include "Features/UnitActions/Generic/Attack.hpp"
#include "Features/UnitStats/Generic/UInt32Stat.hpp"
#include "Features/UnitTraits/ImmuneMelee.hpp"

#include <memory>

namespace sw::features::unit_actions
{
	class ShadowStrike final : public generic::Attack<unit_traits::ImmuneMelee>
	{
	public:
		constexpr static const char* Name = "ShadowStrike";

		ShadowStrike(std::shared_ptr<unit_stats::generic::UInt32Stat> stat) :
				generic::Attack<unit_traits::ImmuneMelee>(stat, 1, 1)
		{}
	};
}
