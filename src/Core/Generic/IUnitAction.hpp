#pragma once

namespace sw::core::generic
{
	template <class TUnit, class TContext>
	class IUnitAction
	{
	protected:
		IUnitAction() = default;

	public:
		virtual bool perform(TUnit& unit, const TContext& context) = 0;
		virtual ~IUnitAction() = default;
	};
}
