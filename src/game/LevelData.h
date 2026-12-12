#pragma once

#include <string>
#include <vector>

#include "Position.h"
#include "RobotData.h"
#include "RobotFactory.h"

struct LevelData {
	LevelData();
	void applyGameDifficulty(int difficultyMultiplier);

	int number;
	int difficulty;
	std::vector<std::string> rows;
	std::vector<RobotData> enemies;
	RobotFactory factory;
};
