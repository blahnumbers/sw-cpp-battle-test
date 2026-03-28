#include "Core/UnitRegistry.hpp"

#include <cassert>
#include <cstdint>
#include <memory>
#include <stdexcept>

namespace sw::core
{
	void UnitRegistry::add(std::unique_ptr<Unit> unit)
	{
		auto id = unit->getId();
		if (_units.contains(id))
		{
			throw std::invalid_argument("Unit already present in the registry");
		}
		_turnOrder.push_back(unit.get());
		_units[id] = std::move(unit);
	}

	void UnitRegistry::remove(uint32_t id)
	{
		auto it = _units.find(id);
		if (it == _units.end())
		{
			throw std::invalid_argument("Unit not present in the registry");
		}

		auto removed = std::erase(_turnOrder, it->second.get());
		assert(removed == 1 && "Inconsistent UnitRegistry state");

		_units.erase(it);
	}

	Unit* UnitRegistry::get(uint32_t id) const
	{
		auto it = _units.find(id);
		return it != _units.end() ? it->second.get() : nullptr;
	}

	size_t UnitRegistry::getCount() const
	{
		return _units.size();
	}

	std::vector<Unit*> UnitRegistry::query(std::function<bool(const Unit& unit)> predicate) const
	{
		std::vector<Unit*> results;
		for (const auto& [id, unit] : _units)
		{
			if (predicate(*unit))
			{
				results.push_back(unit.get());
			}
		}
		return results;
	}

	void UnitRegistry::executeOrdered(std::function<void(Unit* unit)> action) const
	{
		for (auto u : _turnOrder)
		{
			action(u);
		}
	}
}
