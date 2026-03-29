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
			if (target == pos || _distance->value == 0)
			{
				return false;
			}

			int64_t dist = static_cast<int64_t>(_distance->value);
			int64_t pX = static_cast<int64_t>(pos.x);
			int64_t pY = static_cast<int64_t>(pos.y);
			int64_t dx = std::clamp(static_cast<int64_t>(target.x) - pX, -dist, dist);
			int64_t dy = std::clamp(static_cast<int64_t>(target.y) - pY, -dist, dist);

			// If unit owns the cell, verify each cell on the way is available. In case we get non-cell-owning
			// units later that need to respect this rule, consider migrating to unit.hasTrait() based checks.
			if (unit.ownsCell())
			{
				int64_t totalSteps = std::max(std::abs(dx), std::abs(dy));
				for (int64_t step = 1LL; step < totalSteps; ++step)
				{
					int64_t ddx = std::clamp(dx, -step, step);
					int64_t ddy = std::clamp(dy, -step, step);
					if (ctx.map.isOccupied(static_cast<uint32_t>(pX + ddx), static_cast<uint32_t>(pY + ddy)))
					{
						--step;
						dx = std::clamp(dx, -step, step);
						dy = std::clamp(dy, -step, step);
						break;
					}
				}
			}

			if (dx == 0 && dy == 0)
			{
				return false;
			}

			if (!ctx.map.moveUnit(unit, static_cast<uint32_t>(pX + dx), static_cast<uint32_t>(pY + dy)))
			{
				// Unit position remained the same. This technically shouldn't happen given current implementation
				// as that means delta was 0 or cell-owning unit attempted to move to an occupied cell,
				// but it's good practice to double check in case Map logic changes or some throwing conditions
				// start getting treated as soft errors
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
