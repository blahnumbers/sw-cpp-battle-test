#pragma once

namespace sw::core::generic
{
	template <class TUnit, class TContext>
	class IUnitAction
	{
	public:
		virtual bool perform(const TUnit& unit, const TContext& context) = 0;
		virtual ~IUnitAction() = default;
	};
}
