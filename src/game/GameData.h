#pragma once

#include <string>

#include "LevelData.h"
#include "RobotData.h"

struct GameData {
	std::string mode;
	int levelNumber;
	int turnNumber;
	bool movementUsedThisTurn;
	int difficulty;
	int modifiers;
	bool abilityUsedThisTurn;
	RobotData player;
	LevelData level;
};
