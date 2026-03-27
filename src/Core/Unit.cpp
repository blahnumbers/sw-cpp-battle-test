#include "Core/Unit.hpp"

#include "Core/ActionContext.hpp"

namespace sw::core
{
	void Unit::performActions(ActionContext& ctx)
	{
		for (auto& a : _actions)
		{
			if (a->perform(*this, ctx))
			{
				break;
			}
		}
	}

	uint32_t Unit::takeDamage(uint32_t amount)
	{
		if (amount > _hp)
		{
			_hp = 0;
		}
		else
		{
			_hp -= amount;
		}
		return _hp;
	}

	uint32_t Unit::restoreHealth(uint32_t amount)
	{
		if (_maxHp - _hp < amount)
		{
			_hp = _maxHp;
		}
		else
		{
			_hp += amount;
		}
		return _hp;
	}
}
