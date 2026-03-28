#pragma once

#include "Features/UnitStats/Generic/UInt32Stat.hpp"

namespace sw::features::unit_stats
{
	struct MarchDistance final : generic::UInt32Stat
	{
		constexpr static const char* Name = "WalkDistance";

		MarchDistance(uint32_t value) :
				generic::UInt32Stat(value)
		{}
	};
}
