#pragma once

#include "Core/Unit.hpp"

#include <cstdint>
#include <functional>
#include <memory>
#include <unordered_map>
#include <vector>

namespace sw::core
{
	class UnitRegistry
	{
	private:
		std::vector<Unit*> _turnOrder;
		std::unordered_map<uint32_t, std::unique_ptr<Unit>> _units;

	public:
		void add(std::unique_ptr<Unit> unit);
		void remove(uint32_t id);
		Unit* get(uint32_t id) const;

		size_t getCount() const;

		[[nodiscard]]
		std::vector<Unit*> query(std::function<bool(const Unit& unit)> predicate) const;

		void executeOrdered(std::function<void(Unit*)> action) const;
	};
}
