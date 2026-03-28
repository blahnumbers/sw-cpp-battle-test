#include "Core/Unit.hpp"

#include "Core/ActionContext.hpp"

namespace sw::core
{
	using namespace sw::math;

	const Vector2& Unit::getMarchTarget() const
	{
		return _marchTarget;
	}

	void Unit::setMarchTarget(uint32_t x, uint32_t y)
	{
		_marchTarget.x = x;
		_marchTarget.y = y;
	}

	void Unit::performActions(const ActionContext& ctx)
	{
		for (auto& a : _actions)
		{
			if (a->perform(*this, ctx))
			{
				ctx.markActed();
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
