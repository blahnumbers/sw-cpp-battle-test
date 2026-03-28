#pragma once

#include "Core/ActionContext.hpp"
#include "Core/Generic/IUnitAction.hpp"
#include "Core/Map.hpp"
#include "Core/Unit.hpp"
#include "Features/UnitStats/MarchDistance.hpp"
#include "IO/Events/MarchEnded.hpp"
#include "IO/Events/UnitMoved.hpp"

#include <cstdint>
#include <memory>

namespace sw::features::unit_actions
{
	class March final : public core::generic::IUnitAction<core::Unit, core::ActionContext>
	{
	private:
		std::shared_ptr<unit_stats::MarchDistance> _distance;

	public:
		March() = delete;

		March(std::shared_ptr<unit_stats::MarchDistance> distance) :
				_distance(distance)
		{}

		bool perform(core::Unit& unit, const core::ActionContext& ctx) override
		{
			auto& target = unit.getMarchTarget();
			auto& pos = unit.getPosition();
			if (target == pos)
			{
				// Already at march position, do nothing
				return false;
			}

			int64_t dist = static_cast<int64_t>(_distance->value);
			int64_t pX = static_cast<int64_t>(pos.x);
			int64_t pY = static_cast<int64_t>(pos.y);
			int64_t dx = std::clamp(static_cast<int64_t>(target.x) - pX, -dist, dist);
			int64_t dy = std::clamp(static_cast<int64_t>(target.y) - pY, -dist, dist);
			if (!ctx.map.moveUnit(unit, static_cast<uint32_t>(pX + dx), static_cast<uint32_t>(pY + dy)))
			{
				// Cell is valid but occupied
				return false;
			}

			auto& newPos = unit.getPosition();
			ctx.eventLog.log(ctx.tick, io::events::UnitMoved{unit.getId(), newPos.x, newPos.y});
			if (target == newPos)
			{
				ctx.eventLog.log(ctx.tick, io::events::MarchEnded{unit.getId(), newPos.x, newPos.y});
			}
			return true;
		}
	};
}
