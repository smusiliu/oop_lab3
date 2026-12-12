#include "RandomLevelGenerator.h"
#include "Robot.h"

#include <algorithm>
#include <vector>

RandomLevelGenerator::RandomLevelGenerator()
	: random_(static_cast<unsigned int>(std::random_device()())) {}

LevelData RandomLevelGenerator::generate(int levelNumber) {
	const int size = std::min(16, 8 + levelNumber);
	LevelData level;
	level.number = levelNumber;
	level.difficulty = levelNumber;
	level.factory = RobotFactory(Position{size / 2 - 1, size / 2 - 1}, 4);
	std::uniform_int_distribution<int> cellRoll(0, 99);
	for (int y = 0; y < size; ++y) {
		std::string row;
		for (int x = 0; x < size; ++x) {
			const int roll = cellRoll(random_);
			row.push_back(roll < 12 ? '#' : (roll < std::min(70, 25 + levelNumber * 5) ? 's' : '.'));
		}
		level.rows.push_back(row);
	}
	level.rows[0][0] = '.';
	const Position factoryPosition = level.factory.topLeft();
	for (int factoryY = factoryPosition.y; factoryY < factoryPosition.y + 2; ++factoryY) {
		for (int factoryX = factoryPosition.x; factoryX < factoryPosition.x + 2; ++factoryX) {
			level.rows[factoryY][factoryX] = '.';
		}
	}
	const int enemyCount = std::min(10, 2 + levelNumber);
	std::uniform_int_distribution<int> coordinate(1, size - 1);
	std::vector<Position> occupiedPositions;
	for (int index = 0; index < enemyCount; ++index) {
		Position position{coordinate(random_), coordinate(random_)};
		bool occupied = true;
		while (occupied) {
			occupied = false;
			for (const Position existing : occupiedPositions) {
				if (existing.x == position.x && existing.y == position.y) occupied = true;
			}
			if (occupied) position = Position{coordinate(random_), coordinate(random_)};
		}
		occupiedPositions.push_back(position);
		level.rows[position.y][position.x] = '.';
		Robot enemy(true, position);
		while (enemy.data().rank < std::max(1, levelNumber)) enemy.rankUp();
		level.enemies.push_back(enemy.data());
	}
	return level;
}

std::string RandomLevelGenerator::modeName() const { return "random"; }
