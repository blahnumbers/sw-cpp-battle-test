#pragma once

#include "Core/Unit.hpp"

#include <cstdint>
#include <functional>
#include <memory>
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

		[[nodiscard]]
		std::vector<uint32_t> query(std::function<bool(uint32_t id, const Unit& unit)> predicate) const;

		void executeOrdered(std::function<void(Unit*)> action) const;
	};
}
