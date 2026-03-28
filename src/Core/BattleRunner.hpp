#pragma once

#include "Core/BattleSession.hpp"
#include "IO/System/CommandParser.hpp"
#include "IO/System/EventLog.hpp"

namespace sw::core
{
	class BattleRunner
	{
	private:
		EventLog _logger;
		io::CommandParser _commandParser;

		// Must be declared after logger to ensure correct initialization
		BattleSession _session;

	public:
		BattleRunner();

		template <class TCommand, class TUnitType>
		BattleRunner& registerUnit()
		{
			_commandParser.add<TCommand>([&](auto cmd) { _session.spawnUnit<TCommand, TUnitType>(cmd); });
			return *this;
		}

		void initSession(std::istream&);
		void runSimulation();
	};
}
