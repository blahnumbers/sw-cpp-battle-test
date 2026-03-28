#pragma once

#include "IO/System/EventLog.hpp"

#include <cstdint>

namespace sw::core
{
	class Map;
	class UnitRegistry;

	struct ActionContext
	{
	public:
		const uint64_t tick;
		Map& map;  // NOT const! Required for unit marching
		const EventLog& eventLog;
		const UnitRegistry& units;

		ActionContext(uint64_t tick, Map& map, EventLog& eventLog, UnitRegistry& units) :
				tick(tick),
				map(map),
				eventLog(eventLog),
				units(units)
		{}

		void markActed() const
		{
			_acted = true;
		}

		bool getActed() const
		{
			return _acted;
		}

	private:
		mutable bool _acted{false};
	};
}
