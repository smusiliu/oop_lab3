#include "LevelData.h"

#include <algorithm>
#include <stdexcept>

#include "Robot.h"

LevelData::LevelData() : number(0), difficulty(0), factory(Position{0, 0}, 4) {}

void LevelData::applyGameDifficulty(int difficultyMultiplier) {
	if (difficultyMultiplier < 1 || difficultyMultiplier > 3) {
		throw std::invalid_argument("Game difficulty must be between 1 and 3.");
	}
	difficulty = std::max(1, difficulty) * difficultyMultiplier;
	for (RobotData& enemy : enemies) {
		while (enemy.rank < difficulty) {
			Robot rankedEnemy(enemy);
			rankedEnemy.rankUp();
			enemy = rankedEnemy.data();
		}
		enemy.attack += difficultyMultiplier - 1;
	}
}
