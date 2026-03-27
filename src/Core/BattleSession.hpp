#pragma once

#include "Core/ActionContext.hpp"
#include "Core/Map.hpp"
#include "Core/UnitRegistry.hpp"
#include "IO/Events/UnitSpawned.hpp"
#include "IO/System/EventLog.hpp"

#include <cstdint>
#include <memory>

namespace sw::core
{
	class BattleSession
	{
	private:
		uint64_t _tick;

		UnitRegistry _unitRegistry;
		std::unique_ptr<Map> _map;

		EventLog& _eventLogger;

		void setupContext(ActionContext& ctx);
		void removeDeadUnits();

	public:
		BattleSession() = delete;

		BattleSession(EventLog& logger) :
				_tick(1),
				_eventLogger(logger)
		{}

		uint64_t getTick() const
		{
			return _tick;
		}

		void initWorld(uint32_t width, uint32_t height);

		template <class TCommand, class TUnitType>
		void spawnUnit(TCommand cmd)
		{
			auto unit = std::make_unique<TUnitType>(cmd);
			_map->addUnit(*unit, cmd.x, cmd.y, unit->ownsCell());
			_unitRegistry.add(std::move(unit));

			_eventLogger.log(_tick, io::events::UnitSpawned{cmd.unitId, TUnitType::Name, cmd.x, cmd.y});
		}

		void unitMarch(uint32_t unitId, uint32_t x, uint32_t y);

		[[nodiscard]]
		bool isActive() const;
		void runStep();
	};
}
