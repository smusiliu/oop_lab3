#pragma once

#include "GameData.h"

class Application {
public:
	int run();

private:
	template <class LevelProvider, int LevelCount>
	void startNewGame(LevelProvider provider, int difficulty);

	template <class LevelProvider, int LevelCount>
	void resumeGame(LevelProvider provider, const GameData& state);

	void loadSavedGame();
};
