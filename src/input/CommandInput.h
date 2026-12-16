#pragma once

#include <iostream>
#include <map>
#include <string>

#include "GameCommand.h"

class CommandInput {
public:
	CommandInput(std::istream& input, std::ostream& messages, const std::string& configPath);
	GameCommand readCommand();
	int readMenuChoice();
	int readDifficulty();
	const char* commandName(GameCommand::Type type) const;

private:
	bool loadConfiguration(const std::string& path);
	void useDefaultConfiguration();
	GameCommand readDetails(GameCommand::Type type);

	std::istream& input_;
	std::ostream& messages_;
	std::map<char, GameCommand::Type> keyMap_;
};
