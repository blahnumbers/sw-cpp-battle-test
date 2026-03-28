#include "Core/BattleSession.hpp"

#include "Core/ActionContext.hpp"
#include "Core/Map.hpp"
#include "IO/Events/MapCreated.hpp"
#include "IO/Events/MarchStarted.hpp"
#include "IO/Events/UnitDied.hpp"

#include <memory>
#include <stdexcept>

namespace sw::core
{
	void BattleSession::initWorld(uint32_t width, uint32_t height)
	{
		if (_map != nullptr)
		{
			throw std::invalid_argument("initWorld error: map is already generated");
		}
		_map = std::make_unique<Map>(width, height);

		_eventLogger.log(_tick, io::events::MapCreated{width, height});
	}

	void BattleSession::unitMarch(uint32_t unitId, uint32_t x, uint32_t y)
	{
		if (_map == nullptr)
		{
			throw std::runtime_error("March error: map needs to be initialized first");
		}
		if (!_map->isPositionValid(x, y))
		{
			throw std::runtime_error("March error: illegal position specified");
		}

		auto unit = _unitRegistry.get(unitId);
		if (unit == nullptr)
		{
			throw std::runtime_error("March error: no unit with id " + std::to_string(unitId) + " found");
		}
		unit->setMarchTarget(x, y);

		auto& pos = unit->getPosition();
		_eventLogger.log(_tick, io::events::MarchStarted{unitId, pos.x, pos.y, x, y});
	}

	bool BattleSession::isActive() const
	{
		return _map != nullptr && _unitRegistry.getCount() > 1;
	}

	bool BattleSession::runStep()
	{
		++_tick;

		ActionContext ctx{_tick, *_map, _eventLogger, _unitRegistry};
		_unitRegistry.executeOrdered([&ctx](Unit* unit) { unit->performActions(ctx); });

		removeDeadUnits();

		return ctx.getActed();
	}

	void BattleSession::removeDeadUnits()
	{
		auto deadUnits = _unitRegistry.query([&](auto& unit) { return !unit.isAlive(); });

		for (auto& unit : deadUnits)
		{
			auto unitId = unit->getId();
			_map->removeUnit(*unit);
			_unitRegistry.remove(unitId);

			_eventLogger.log(_tick, io::events::UnitDied{unitId});
		}
	}
}
