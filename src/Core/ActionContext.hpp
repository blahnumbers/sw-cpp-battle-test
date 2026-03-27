#pragma once

#include "IO/System/IEventLogger.hpp"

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
		IEventLogger& eventLog;
		UnitRegistry& units;
	};
}
