#include "Core/BattleRunner.hpp"
#include "Features/UnitTypes.hpp"

#include <IO/Commands/CreateMap.hpp>
#include <IO/Commands/March.hpp>
#include <IO/Commands/SpawnHunter.hpp>
#include <IO/Commands/SpawnSwordsman.hpp>
#include <IO/Events/MapCreated.hpp>
#include <IO/Events/MarchEnded.hpp>
#include <IO/Events/MarchStarted.hpp>
#include <IO/Events/UnitAttacked.hpp>
#include <IO/Events/UnitDied.hpp>
#include <IO/Events/UnitMoved.hpp>
#include <IO/Events/UnitSpawned.hpp>
#include <IO/System/CommandParser.hpp>
#include <IO/System/EventLog.hpp>
#include <IO/System/PrintDebug.hpp>
#include <cerrno>
#include <cstring>
#include <fstream>
#include <iostream>
#include <stdexcept>

int main(int argc, char** argv)
{
	using namespace sw;

#ifndef DEBUG
	if (argc != 2)
	{
		throw std::runtime_error("Error: No file specified in command line argument");
	}

	std::ifstream file(argv[1]);
#else
	std::ifstream file("../commands_example.txt");
#endif
	if (!file)
	{
		std::string err("File error: ");
		throw std::runtime_error(err + strerror(errno));
	}

	core::BattleRunner runner;
	runner.registerUnit<io::commands::SpawnSwordsman, features::unit_types::Swordsman>()
		.registerUnit<io::commands::SpawnHunter, features::unit_types::Hunter>();

	runner.initSession(file);
	runner.runSimulation();

	return 0;
}
