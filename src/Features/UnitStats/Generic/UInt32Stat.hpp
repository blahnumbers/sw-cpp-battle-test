#pragma once

#include <cstdint>

namespace sw::features::unit_stats::generic
{
	struct UInt32Stat
	{
		uint32_t value;

	protected:
		UInt32Stat() = delete;

		UInt32Stat(uint32_t v)
		{
			value = v;
		}
	};
}
