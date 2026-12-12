#include "Application.h"

#include <iostream>
#include <cstdlib>
#include <random>
#include <string>

#include "CommandInput.h"
#include "ConsoleGameView.h"
#include "FixedLevelGenerator.h"
#include "Game.h"
#include "GameData.h"
#include "InfiniteLevelGenerator.h"
#include "RandomLevelGenerator.h"
#include "Robot.h"
#include "SaveManager.h"
#include "FileConfiguredGameView.h"

int Application::run() {
	std::srand(static_cast<unsigned int>(std::random_device()()));
	while (true) {
		std::cout << "\nRobot game\n1. New fixed-level game\n2. New random-level game\n"
			<< "3. New infinite game\n4. Load saved game\n0. Exit\nChoice: ";
		int choice = -1;
		if (!(std::cin >> choice)) return 0;
		if (choice == 0) return 0;
		try {
			if (choice == 1 || choice == 2 || choice == 3) {
				CommandInput input(std::cin, std::cout, "config/controls.cfg");
				const int difficulty = input.readDifficulty();
				if (choice == 1) startNewGame<FixedLevelGenerator, 2>(FixedLevelGenerator("config/levels.txt"), difficulty);
				else if (choice == 2) startNewGame<RandomLevelGenerator, 3>(RandomLevelGenerator(), difficulty);
				else startNewGame<InfiniteLevelGenerator, 0>(InfiniteLevelGenerator(), difficulty);
			}
			else if (choice == 4) loadSavedGame();
			else std::cout << "Unknown menu choice.\n";
		} catch (const std::exception& error) {
			std::cout << "Could not start the game: " << error.what() << '\n';
		}
	}
}

template <class LevelProvider, int LevelCount>
void Application::startNewGame(LevelProvider provider, int difficulty) {
	GameData state;
	state.mode = provider.modeName();
	state.levelNumber = 1;
	state.turnNumber = 0;
	state.movementUsedThisTurn = false;
	state.difficulty = difficulty;
	state.modifiers = difficulty == 1 ? 0 : (std::rand() % 16);
	state.abilityUsedThisTurn = false;
	Robot player(false, Position{0, 0});
	state.player = player.data();
	state.player.attack += difficulty - 1;
	state.player.maximumHealth += (difficulty - 1) * 10;
	state.player.health = state.player.maximumHealth;
	state.level = provider.generate(1);
	state.level.applyGameDifficulty(difficulty);
	state.level.rows[0][0] = '.';
	resumeGame<LevelProvider, LevelCount>(provider, state);
}

template <class LevelProvider, int LevelCount>
void Application::resumeGame(LevelProvider provider, const GameData& state) {
	CommandInput input(std::cin, std::cout, "config/controls.cfg");
	SaveManager saves;
	if (state.mode == "fixed") {
		::ConsoleGameView view(std::cout);
		Game<LevelProvider, LevelCount, ::ConsoleGameView> game(provider, state);
		game.run(input, view, saves, "savegame.txt");
	} else {
		FileConfiguredGameView view(std::cout, "config/visualization.cfg");
		Game<LevelProvider, LevelCount, FileConfiguredGameView> game(provider, state);
		game.run(input, view, saves, "savegame.txt");
	}
}

void Application::loadSavedGame() {
	SaveManager saves;
	GameData state;
	std::string error;
	if (!saves.load("savegame.txt", state, error)) {
		std::cout << error << '\n';
		return;
	}
	if (state.mode == "fixed" && state.levelNumber <= 2) resumeGame<FixedLevelGenerator, 2>(FixedLevelGenerator("config/levels.txt"), state);
	else if (state.mode == "random" && state.levelNumber <= 3) resumeGame<RandomLevelGenerator, 3>(RandomLevelGenerator(), state);
	else if (state.mode == "infinite") resumeGame<InfiniteLevelGenerator, 0>(InfiniteLevelGenerator(), state);
	else std::cout << "The save references an unknown game mode.\n";
}



