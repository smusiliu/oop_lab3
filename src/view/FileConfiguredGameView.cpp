#include "FileConfiguredGameView.h"

#include <fstream>
#include <iostream>

FileConfiguredGameView::FileConfiguredGameView(std::ostream& output, const std::string& configPath)
	: output_(output), displayMode_(0) {
	if (!loadSymbols(configPath)) {
		useDefaultSymbols();
		output_ << "Invalid config/visualization.cfg. Default symbols are active.\n";
	}
}

void FileConfiguredGameView::draw(const GameData& state) {
	output_ << "Level " << state.levelNumber << " / turn " << state.turnNumber
		<< " / difficulty " << state.difficulty << " / view " << displayMode_ << '\n';
	for (int y = 0; y < static_cast<int>(state.level.rows.size()); ++y) {
		for (int x = 0; x < static_cast<int>(state.level.rows[y].size()); ++x) {
			char symbol = state.level.rows[y][x];
			const Position factory = state.level.factory.topLeft();
			if (x >= factory.x && x < factory.x + 2 && y >= factory.y && y < factory.y + 2) symbol = 'F';
			if (x == state.player.position.x && y == state.player.position.y) symbol = '@';
			for (const RobotData& enemy : state.level.enemies) {
				if (enemy.position.x == x && enemy.position.y == y && enemy.health > 0) symbol = 'E';
			}
			if (displayMode_ == 1 && symbol != 'E' && symbol != '@') symbol = '.';
			else if (displayMode_ == 2 && symbol != '#') symbol = '.';
			else if (displayMode_ == 3 && symbol != 's') symbol = '.';
			drawCell(symbol);
		}
		output_ << '\n';
	}
	output_ << "HP " << state.player.health << '/' << state.player.maximumHealth
		<< " Energy " << state.player.energy << '/' << state.player.maximumEnergy
		<< " Rank " << state.player.rank << " XP " << state.player.experience << '\n';
}

void FileConfiguredGameView::switchMode() { displayMode_ = (displayMode_ + 1) % 4; }
void FileConfiguredGameView::message(const std::string& text) { output_ << text << '\n'; }

bool FileConfiguredGameView::loadSymbols(const std::string& path) {
	std::ifstream input(path.c_str());
	if (!input) return false;
	std::map<char, std::string> parsedSymbols;
	std::map<char, std::string> parsedColors;
	std::string entityName;
	std::string value;
	std::string color;
	while (input >> entityName >> value >> color) {
		if (entityName != "space" && entityName.size() != 1) return false;
		const char entity = entityName == "space" ? ' ' : entityName[0];
		if (value.size() != 1 || parsedSymbols.count(entity) != 0) return false;
		parsedSymbols[entity] = value;
		if (color == "default") parsedColors[entity] = "";
		else if (color == "red") parsedColors[entity] = "\033[31m";
		else if (color == "green") parsedColors[entity] = "\033[32m";
		else if (color == "yellow") parsedColors[entity] = "\033[33m";
		else if (color == "blue") parsedColors[entity] = "\033[34m";
		else if (color == "magenta") parsedColors[entity] = "\033[35m";
		else if (color == "cyan") parsedColors[entity] = "\033[36m";
		else return false;
	}
	if (input.bad() || parsedSymbols.size() != 7) return false;
	for (char entitySymbol : std::string("@E#.sF ")) {
		if (parsedSymbols.count(entitySymbol) == 0) return false;
	}
	symbols_.swap(parsedSymbols);
	colors_.swap(parsedColors);
	return true;
}

void FileConfiguredGameView::useDefaultSymbols() {
	symbols_['@'] = "@"; symbols_['E'] = "E"; symbols_['#'] = "#";
	symbols_['.'] = "."; symbols_['s'] = "s"; symbols_['F'] = "F";
	symbols_[' '] = " ";
	colors_['@'] = "\033[36m"; colors_['E'] = "\033[31m";
	colors_['#'] = "\033[33m"; colors_['.'] = "";
	colors_['s'] = "\033[35m"; colors_['F'] = "\033[34m";
	colors_[' '] = "";
}

void FileConfiguredGameView::drawCell(char symbol) {
	const std::map<char, std::string>::const_iterator configuredSymbol = symbols_.find(symbol);
	const std::map<char, std::string>::const_iterator configuredColor = colors_.find(symbol);
	if (configuredColor != colors_.end()) output_ << configuredColor->second;
	output_ << (configuredSymbol == symbols_.end() ? std::string(1, symbol) : configuredSymbol->second);
	if (configuredColor != colors_.end() && !configuredColor->second.empty()) output_ << "\033[0m";
}
