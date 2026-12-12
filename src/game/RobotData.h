#pragma once

#include <array>
#include <vector>

#include "Position.h"

struct RobotData {
	Position position;
	int health;
	int maximumHealth;
	int attack;
	int speed;
	int attackBoost;
	int attackBoostTurns;
	bool attackBoostFresh;
	int energy;
	int maximumEnergy;
	int rank;
	int experience;
	int experienceToRankUp;
	int pendingRankUps;
	int slowTurns;
	int burningTurns;
	int shield;
	bool overloaded;
	std::array<int, 4> abilityLevels;
	std::array<int, 3> inventory;
};




