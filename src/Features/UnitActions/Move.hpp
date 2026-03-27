#pragma once

#include "Core/ActionContext.hpp"
#include "Core/Generic/IUnitAction.hpp"
#include "Core/Unit.hpp"

#include <stdexcept>

namespace sw::features::unit_actions
{
	using namespace sw::core;

	class Move final : public IUnitAction<Unit, ActionContext>
	{
	private:
		uint32_t _distance;

	public:
		Move() = delete;

		Move(uint32_t distance) :
				_distance(distance)
		{}

		bool perform(const Unit& unit, const ActionContext& ctx) override
		{
			throw std::invalid_argument("Move action not yet implemented");
			return true;
		}
	};
}
