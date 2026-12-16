#pragma once

#include <string>

#include "LevelData.h"
#include "DifficultyModifiers.h"
#include "RobotData.h"

struct GameData {
	std::string mode;
	int levelNumber;
	int turnNumber;
	bool movementUsedThisTurn;
	int difficulty;
	DifficultyModifiers modifiers;
	bool abilityUsedThisTurn;
	RobotData player;
	LevelData level;
};
