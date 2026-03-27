#pragma once

#include "Core/Generic/IMap.hpp"
#include "Math/Vector2.hpp"

#include <cstdint>

namespace sw::core::generic
{
	class IPlaceable
	{
	private:
		uint32_t _id;
		math::Vector2 _position;

	protected:
		friend void IMap::setPosition(IPlaceable&, const math::Vector2& position);
		friend void IMap::setPosition(IPlaceable&, uint32_t x, uint32_t y);

	public:
		IPlaceable() = delete;

		IPlaceable(uint32_t id, math::Vector2 position) :
				_id(id),
				_position(std::move(position))
		{}

		uint32_t getId() const noexcept
		{
			return _id;
		}

		const math::Vector2& getPosition() const
		{
			return _position;
		}
	};

	inline void IMap::setPosition(IPlaceable& placeable, const math::Vector2& position)
	{
		placeable._position = position;
	}

	inline void IMap::setPosition(IPlaceable& placeable, uint32_t x, uint32_t y)
	{
		placeable._position.x = x;
		placeable._position.y = y;
	}
}
