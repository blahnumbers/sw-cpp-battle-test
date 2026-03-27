#pragma once

#include "Math/Vector2.hpp"

namespace sw::core::generic
{
	class IPlaceable;

	class IMap
	{
	public:
		void setPosition(IPlaceable&, const math::Vector2&);
		void setPosition(IPlaceable&, uint32_t x, uint32_t y);
	};
}
