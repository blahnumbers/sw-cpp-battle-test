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
	class Unit : public generic::IPlaceable
	{
	private:
		uint32_t _hp;
		uint32_t _maxHp;

	protected:
		math::Vector2 _marchTarget;

		// Actions are executed in-order
		std::vector<std::unique_ptr<generic::IUnitAction<Unit, ActionContext>>> _actions;
		TypeRegistry _stats;
		TypeRegistry _traits;

		Unit(const uint32_t id, math::Vector2 position, const uint32_t hp = 0) :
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

	public:
		virtual const char* typeName() const
		{
			return "";
		}

		uint32_t getHealth() const
		{
			return _hp;
		}

		uint32_t getMaxHealth() const
		{
			return _maxHp;
		}

		const math::Vector2& getMarchTarget() const;
		void setMarchTarget(uint32_t x, uint32_t y);

		template <typename TTrait>
		[[nodiscard]]
		bool hasTrait() const
		{
			return _traits.get<TTrait>() != nullptr;
		}

		template <typename TTrait>
		const std::shared_ptr<const TTrait> getTraitInfo() const
		{
			return _traits.get<TTrait>();
		}

		template <typename TStat>
		std::shared_ptr<TStat> getStat() const
		{
			return _stats.get<TStat>();
		}

		virtual bool ownsCell() const
		{
			return true;
		}

		virtual bool isAlive() const
		{
			return _hp > 0;
		}

		void performActions(const ActionContext& ctx);

		uint32_t takeDamage(uint32_t amount);
		uint32_t restoreHealth(uint32_t amount);
	};
}
