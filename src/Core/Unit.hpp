#pragma once

#include "Core/ActionContext.hpp"
#include "Core/Common.h"
#include "Core/Generic/IPlaceable.hpp"
#include "Core/Generic/IUnitAction.hpp"
#include "Core/TypeRegistry.hpp"
#include "Math/Vector2.hpp"

#include <cstdint>
#include <memory>
#include <stdexcept>
#include <vector>

namespace sw::core
{
	using namespace sw::math;
	using namespace sw::core::generic;

	class Unit : public IPlaceable
	{
	private:
		uint32_t _hp;
		uint32_t _maxHp;

	protected:
		Vector2 _marchTarget;

		// Actions are executed in-order
		std::vector<std::unique_ptr<IUnitAction<Unit, ActionContext>>> _actions;
		TypeRegistry _traits;

	public:
		Unit() = delete;

		Unit(const uint32_t id, Vector2 position, const uint32_t hp = 0) :
				IPlaceable(id, position),
				_marchTarget(position),
				_hp(hp),
				_maxHp(hp)
		{
			if (id == constants::EMPTY_UNIT_ID)
			{
				throw std::invalid_argument("Unit initialization error: invalid id specified");
			}
		}

		virtual ~Unit() = default;

		const Vector2& getMarchTarget() const;
		void setMarchTarget(uint32_t x, uint32_t y);

		template <typename TTrait>
		[[nodiscard]]
		bool hasTrait() const
		{
			return _traits.get<TTrait>() != nullptr;
		}

		virtual bool ownsCell() const
		{
			return true;
		}

		virtual bool isAlive() const
		{
			return _hp > 0;
		}

		void performActions(ActionContext& ctx);

		uint32_t takeDamage(uint32_t amount);
		uint32_t restoreHealth(uint32_t amount);
	};
}
