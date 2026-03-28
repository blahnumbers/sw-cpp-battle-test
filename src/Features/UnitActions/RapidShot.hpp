#pragma once

#include "Features/UnitActions/Generic/Attack.hpp"
#include "Features/UnitStats/Generic/UInt32Stat.hpp"
#include "Features/UnitTraits/ImmuneRanged.hpp"

#include <memory>

namespace sw::features::unit_actions
{
	class RapidShot final : public generic::Attack<unit_traits::ImmuneRanged>
	{
	private:
		constexpr static const uint32_t MinRange = 2;

	public:
		constexpr static const char* Name = "RapidShot";

		RapidShot(std::shared_ptr<unit_stats::generic::UInt32Stat> stat, uint32_t range) :
				generic::Attack<unit_traits::ImmuneRanged>(stat, MinRange, std::max(MinRange, range))
		{}
	};
}
