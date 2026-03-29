#pragma once

#include <concepts>
#include <cstdint>

namespace sw::features::unit_traits::generic
{
	template <typename T>
	concept DebuffTrait = requires(const T t) {
		{ t.distanceDecrease } -> std::convertible_to<uint32_t>;
		{ t.damageDecrease } -> std::convertible_to<uint32_t>;
	};

	struct AppliesDebuffTrait
	{
		uint32_t distanceDecrease{};
		uint32_t damageDecrease{};
	};

	static_assert(DebuffTrait<AppliesDebuffTrait>);
}
