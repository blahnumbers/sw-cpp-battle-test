#pragma once

#include <concepts>
#include <random>

namespace sw::utility
{
	class Random
	{
	private:
		std::mt19937_64 _mt;

		Random() :
				_mt(std::random_device{}())
		{}

	public:
		Random(const Random&) = delete;
		Random& operator=(const Random&) = delete;
		Random(Random&&) = delete;
		Random& operator=(Random&&) = delete;

		template <std::unsigned_integral T>
		static T range(T min, T max)
		{
			thread_local static Random instance;
			std::uniform_int_distribution<T> dis(min, max);
			return dis(instance._mt);
		}
	};
}
