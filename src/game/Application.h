#pragma once

#include "GameData.h"

#include <iosfwd>

class CommandInput;
class ConsoleGameView;

class Application {
public:
	explicit Application(std::istream& input, std::ostream& output);
	int run();

private:
	template <class LevelProvider, int LevelCount>
	void startNewGame(LevelProvider provider, int difficulty, CommandInput& input, ConsoleGameView& menuView);

	template <class LevelProvider, int LevelCount>
	void resumeGame(LevelProvider provider, const GameData& state, CommandInput& input);

	void loadSavedGame(CommandInput& input, ConsoleGameView& menuView);

	std::istream& input_;
	std::ostream& output_;
};
