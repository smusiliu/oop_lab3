#include "ConsoleGameView.h"

#include <iostream>

ConsoleGameView::ConsoleGameView(std::ostream& output) : output_(output), displayMode_(0) {}

void ConsoleGameView::draw(const GameData& state) {
	output_ << "Level " << state.levelNumber << " / turn " << state.turnNumber
		<< " / view " << displayMode_ << '\n';
	for (int y = 0; y < static_cast<int>(state.level.rows.size()); ++y) {
		for (int x = 0; x < static_cast<int>(state.level.rows[y].size()); ++x) {
			char symbol = state.level.rows[y][x];
			const Position factory = state.level.factory.topLeft();
			if (x >= factory.x && x < factory.x + 2 && y >= factory.y && y < factory.y + 2) symbol = 'F';
			if (x == state.player.position.x && y == state.player.position.y) symbol = '@';
			for (const RobotData& enemy : state.level.enemies) {
				if (enemy.position.x == x && enemy.position.y == y && enemy.health > 0) symbol = 'E';
			}
			if (displayMode_ == 1 && symbol == 'E') output_ << "\033[31m";
			else if (displayMode_ == 2 && symbol == '#') output_ << "\033[33m";
			else if (displayMode_ == 3 && symbol == 's') output_ << "\033[35m";
			output_ << symbol;
			if ((displayMode_ == 1 && symbol == 'E') || (displayMode_ == 2 && symbol == '#') ||
				(displayMode_ == 3 && symbol == 's')) output_ << "\033[0m";
		}
		output_ << '\n';
	}
	output_ << "HP " << state.player.health << '/' << state.player.maximumHealth
		<< " Energy " << state.player.energy << '/' << state.player.maximumEnergy
		<< " Rank " << state.player.rank << " XP " << state.player.experience << '\n';
	output_ << "Abilities:";
	for (int index = 0; index < 4; ++index) {
		if (state.player.abilityLevels[index] > 0) output_ << ' ' << index + 1 << "(L" << state.player.abilityLevels[index] << ')';
	}
	output_ << "\nControls are loaded from config/controls.cfg.\n";
}

void ConsoleGameView::switchMode() { displayMode_ = (displayMode_ + 1) % 4; }

void ConsoleGameView::message(const std::string& text) { output_ << text << '\n'; }

