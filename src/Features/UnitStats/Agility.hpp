#pragma once

#include "Features/UnitStats/Generic/UInt32Stat.hpp"

namespace sw::features::unit_stats
{
	struct Agility final : generic::UInt32Stat
	{
		constexpr static const char* Name = "Agility";

		Agility(uint32_t value) :
				generic::UInt32Stat(value)
		{}
	};
}
