#include "CommandInput.h"

#include <fstream>
#include <set>
#include <sstream>

namespace {
const std::size_t kRequiredCommandCount = 12;
}

CommandInput::CommandInput(std::istream& input, std::ostream& messages, const std::string& configPath)
	: input_(input), messages_(messages) {
	if (!loadConfiguration(configPath)) {
		useDefaultConfiguration();
		messages_ << "Invalid controls configuration. Default controls are active.\n";
	}
}

const char* CommandInput::commandName(GameCommand::Type type) const {
	switch (type) {
	case GameCommand::Type::MoveUp: return "move_up";
	case GameCommand::Type::MoveDown: return "move_down";
	case GameCommand::Type::MoveLeft: return "move_left";
	case GameCommand::Type::MoveRight: return "move_right";
	case GameCommand::Type::Wait: return "wait";
	case GameCommand::Type::UseAbility: return "ability";
	case GameCommand::Type::UseItem: return "item";
	case GameCommand::Type::Save: return "save";
	case GameCommand::Type::Load: return "load";
	case GameCommand::Type::SwitchView: return "view";
	case GameCommand::Type::Upgrade: return "upgrade";
	case GameCommand::Type::ReturnToMenu: return "menu";
	default: return "invalid";
	}
}

int CommandInput::readDifficulty() {
	messages_ << "Difficulty: 1. Easy  2. Normal  3. Hard\nChoice: ";
	int difficulty = 2;
	if (!(input_ >> difficulty) || difficulty < 1 || difficulty > 3) {
		input_.clear();
	input_.ignore(10000, '\n');
		messages_ << "Invalid choice. Normal difficulty selected.\n";
		return 2;
	}
	return difficulty;
}

int CommandInput::readMenuChoice() {
	int choice = -1;
	if (input_ >> choice) return choice;
	if (input_.eof()) return 0;
	input_.clear();
	input_.ignore(10000, '\n');
	return -1;
}

bool CommandInput::loadConfiguration(const std::string& path) {
	std::ifstream file(path.c_str());
	if (!file) return false;
	std::map<char, GameCommand::Type> parsed;
	std::set<std::string> seenCommands;
	std::string line;
	while (std::getline(file, line)) {
		if (line.size() >= 3 && static_cast<unsigned char>(line[0]) == 0xEF &&
			static_cast<unsigned char>(line[1]) == 0xBB && static_cast<unsigned char>(line[2]) == 0xBF) {
			line.erase(0, 3);
		}
		if (line.empty()) continue;
		std::istringstream row(line);
		std::string name;
		std::string key;
		std::string extra;
		if (!(row >> name >> key) || (row >> extra) || key.size() != 1 ||
			seenCommands.count(name) != 0) return false;
		GameCommand::Type type = GameCommand::Type::Invalid;
		for (int value = 0; value < static_cast<int>(kRequiredCommandCount); ++value) {
			const GameCommand::Type candidate = static_cast<GameCommand::Type>(value);
			if (name == commandName(candidate)) type = candidate;
		}
		if (type == GameCommand::Type::Invalid || parsed.count(key[0]) != 0) return false;
		parsed[key[0]] = type;
		seenCommands.insert(name);
	}
	if (file.bad() || seenCommands.size() != kRequiredCommandCount) return false;
	keyMap_.swap(parsed);
	return true;
}

void CommandInput::useDefaultConfiguration() {
	keyMap_.clear();
	keyMap_['w'] = GameCommand::Type::MoveUp;
	keyMap_['s'] = GameCommand::Type::MoveDown;
	keyMap_['a'] = GameCommand::Type::MoveLeft;
	keyMap_['d'] = GameCommand::Type::MoveRight;
	keyMap_['.'] = GameCommand::Type::Wait;
	keyMap_['u'] = GameCommand::Type::UseAbility;
	keyMap_['i'] = GameCommand::Type::UseItem;
	keyMap_['k'] = GameCommand::Type::Save;
	keyMap_['l'] = GameCommand::Type::Load;
	keyMap_['v'] = GameCommand::Type::SwitchView;
	keyMap_['g'] = GameCommand::Type::Upgrade;
	keyMap_['q'] = GameCommand::Type::ReturnToMenu;
}

GameCommand CommandInput::readDetails(GameCommand::Type type) {
	GameCommand command{type, 0, Position{0, 0}};
	if (type == GameCommand::Type::UseAbility) {
		messages_ << "Ability number: ";
		input_ >> command.selection;
		if (command.selection == 2 || command.selection == 4) {
			messages_ << "Target x y: ";
			input_ >> command.target.x >> command.target.y;
		}
	} else if (type == GameCommand::Type::UseItem || type == GameCommand::Type::Upgrade) {
		messages_ << (type == GameCommand::Type::UseItem ? "Choose item number (1-3): " : "Choose ability number (1-4): ");
		input_ >> command.selection;
	}
	return command;
}

GameCommand CommandInput::readCommand() {
	messages_ << "Command: ";
	char key = '\0';
	if (!(input_ >> key)) return GameCommand{GameCommand::Type::ReturnToMenu, 0, Position{0, 0}};
	const std::map<char, GameCommand::Type>::const_iterator found = keyMap_.find(key);
	if (found == keyMap_.end()) return GameCommand{GameCommand::Type::Invalid, 0, Position{0, 0}};
	return readDetails(found->second);
}
