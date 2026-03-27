#pragma once

#include "IO/System/EventLog.hpp"

#include <cstdint>

namespace sw::core
{
	class Map;
	class UnitRegistry;
	class Unit;

	struct ActionContext
	{
		uint64_t tick;
		Unit& unit;
		Map& map;
		EventLog& eventLog;
		UnitRegistry& units;
	};
}
