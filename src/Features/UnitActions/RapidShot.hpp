#pragma once

#include "Features/UnitActions/Generic/RangedAttack.hpp"
#include "Features/UnitStats/Generic/UInt32Stat.hpp"

#include <memory>

namespace sw::features::unit_actions
{
	class RapidShot final : public generic::RangedAttack
	{
	private:
		constexpr static const uint32_t MinRange = 2;

	public:
		constexpr static const char* Name = "RapidShot";

		RapidShot(std::shared_ptr<unit_stats::generic::UInt32Stat> stat, uint32_t range) :
				generic::RangedAttack(stat, MinRange, std::max(MinRange, range))
		{}
	};
}
