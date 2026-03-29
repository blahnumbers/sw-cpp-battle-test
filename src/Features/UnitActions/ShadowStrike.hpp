#pragma once

#include "Features/UnitActions/Generic/MeleeAttack.hpp"
#include "Features/UnitStats/Generic/UInt32Stat.hpp"

#include <memory>

namespace sw::features::unit_actions
{
	class ShadowStrike final : public generic::MeleeAttack
	{
	public:
		constexpr static const char* Name = "ShadowStrike";

		ShadowStrike(std::shared_ptr<unit_stats::generic::UInt32Stat> stat) :
				generic::MeleeAttack(stat)
		{}
	};
}
