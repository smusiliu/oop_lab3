#include "Application.h"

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

Application::Application(std::istream& input, std::ostream& output)
	: input_(input), output_(output) {}

int Application::run() {
	std::srand(static_cast<unsigned int>(std::random_device()()));
	CommandInput input(input_, output_, "config/controls.cfg");
	ConsoleGameView menuView(output_);
	bool keepRunning = true;
	while (keepRunning) {
		menuView.message("\nRobot game\n1. New fixed-level game\n2. New random-level game\n"
			"3. New infinite game\n4. Load saved game\n0. Exit\nChoice: ");
		const int choice = input.readMenuChoice();
		if (choice == 0) {
			keepRunning = false;
			continue;
		}
		try {
			if (choice == 1 || choice == 2 || choice == 3) {
				const int difficulty = input.readDifficulty();
				if (choice == 1) {
					startNewGame<FixedLevelGenerator, 2>(FixedLevelGenerator("config/levels.txt"), difficulty, input, menuView);
				} else if (choice == 2) {
					startNewGame<RandomLevelGenerator, 3>(RandomLevelGenerator(), difficulty, input, menuView);
				} else {
					startNewGame<InfiniteLevelGenerator, 0>(InfiniteLevelGenerator(), difficulty, input, menuView);
				}
			} else if (choice == 4) {
				loadSavedGame(input, menuView);
			} else {
				menuView.message("Unknown menu choice.");
			}
		} catch (const std::exception& error) {
			menuView.message(std::string("Could not start the game: ") + error.what());
		}
	}
	return 0;
}

template <class LevelProvider, int LevelCount>
void Application::startNewGame(LevelProvider provider, int difficulty,
	CommandInput& input, ConsoleGameView& menuView) {
	GameData state = {};
	state.mode = provider.modeName();
	state.levelNumber = 1;
	state.turnNumber = 0;
	state.movementUsedThisTurn = false;
	state.difficulty = difficulty;
	const DifficultyModifier availableModifiers[] = {
		DifficultyModifier::OneAbilityPerTurn,
		DifficultyModifier::ApplyRandomStatusEachTurn,
		DifficultyModifier::PreserveStatusesBetweenLevels,
		DifficultyModifier::DisableAbilityUpgrades
	};
	if (difficulty > 1) {
		for (std::size_t index = 0; index < sizeof(availableModifiers) / sizeof(availableModifiers[0]); ++index) {
			state.modifiers.set(availableModifiers[index], std::rand() % 2 != 0);
		}
	}
	state.abilityUsedThisTurn = false;
	Robot player(false, Position{0, 0});
	state.player = player.data();
	state.player.attack += difficulty - 1;
	state.player.maximumHealth += (difficulty - 1) * 10;
	state.player.health = state.player.maximumHealth;
	state.level = provider.generate(1);
	state.level.applyGameDifficulty(difficulty);
	state.level.rows[0][0] = '.';
	resumeGame<LevelProvider, LevelCount>(provider, state, input);
	(void)menuView;
}

template <class LevelProvider, int LevelCount>
void Application::resumeGame(LevelProvider provider, const GameData& state, CommandInput& input) {
	SaveManager saves;
	if (state.mode == "fixed") {
		ConsoleGameView view(output_);
		Game<LevelProvider, LevelCount, ConsoleGameView> game(provider, state);
		game.run(input, view, saves, "savegame.txt");
	} else {
		FileConfiguredGameView view(output_, "config/visualization.cfg");
		Game<LevelProvider, LevelCount, FileConfiguredGameView> game(provider, state);
		game.run(input, view, saves, "savegame.txt");
	}
}

void Application::loadSavedGame(CommandInput& input, ConsoleGameView& menuView) {
	SaveManager saves;
	GameData state = {};
	std::string error;
	if (!saves.load("savegame.txt", state, error)) {
		menuView.message(error);
		return;
	}
	if (state.mode == "fixed" && state.levelNumber <= 2) {
		resumeGame<FixedLevelGenerator, 2>(FixedLevelGenerator("config/levels.txt"), state, input);
	} else if (state.mode == "random" && state.levelNumber <= 3) {
		resumeGame<RandomLevelGenerator, 3>(RandomLevelGenerator(), state, input);
	} else if (state.mode == "infinite") {
		resumeGame<InfiniteLevelGenerator, 0>(InfiniteLevelGenerator(), state, input);
	} else {
		menuView.message("The save references an unknown game mode.");
	}
}
