#include "Core/BattleRunner.hpp"

#include "Core/BattleSession.hpp"
#include "IO/Commands/CreateMap.hpp"
#include "IO/Commands/March.hpp"

namespace sw::core
{
	BattleRunner::BattleRunner() :
			_session(_logger)
	{
		_commandParser.add<io::commands::CreateMap>([&](auto command)
													{ _session.initWorld(command.width, command.height); });
		_commandParser.add<io::commands::March>(
			[&](auto command) { _session.unitMarch(command.unitId, command.targetX, command.targetY); });
	}

	void BattleRunner::initSession(std::istream& stream)
	{
		_commandParser.parse(stream);
	}

	void BattleRunner::runSimulation()
	{
		while (_session.isActive())
		{
			if (!_session.runStep())
			{
				break;
			}
		}
	}
}
