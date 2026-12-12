#include "FixedLevelGenerator.h"
#include "Robot.h"

#include <fstream>
#include <stdexcept>

FixedLevelGenerator::FixedLevelGenerator(const std::string& filePath) : filePath_(filePath) {}

LevelData FixedLevelGenerator::generate(int levelNumber) {
	std::ifstream input(filePath_.c_str());
	if (!input) throw std::runtime_error("Cannot open fixed-level file: " + filePath_);
	if (input.peek() == 0xEF) {
		input.get();
		input.get();
		input.get();
	}
	int levelCount = 0;
	if (!(input >> levelCount) || levelCount <= 0 || levelNumber < 1 || levelNumber > levelCount) {
		throw std::runtime_error("The fixed-level file does not contain the requested level.");
	}
	for (int number = 1; number <= levelCount; ++number) {
		int width = 0;
		int height = 0;
		int enemyCount = 0;
		if (!(input >> width >> height >> enemyCount) || width < 5 || height < 5 ||
			width > 30 || height > 30 || enemyCount < 1 || enemyCount > 20) {
			throw std::runtime_error("Invalid fixed-level header.");
		}
		LevelData level;
		level.number = number;
		level.difficulty = number;
		level.factory = RobotFactory(Position{width / 2 - 1, height / 2 - 1}, 4);
		std::string row;
		for (int y = 0; y < height; ++y) {
			if (!(input >> row) || static_cast<int>(row.size()) != width) {
				throw std::runtime_error("Invalid row in fixed-level file.");
			}
			for (char cell : row) {
				if (cell != '.' && cell != '#' && cell != 's') {
					throw std::runtime_error("Unknown cell symbol in fixed-level file.");
				}
			}
			level.rows.push_back(row);
		}
		const Position factoryPosition = level.factory.topLeft();
		for (int factoryY = factoryPosition.y; factoryY < factoryPosition.y + 2; ++factoryY) {
			for (int factoryX = factoryPosition.x; factoryX < factoryPosition.x + 2; ++factoryX) {
				level.rows[factoryY][factoryX] = '.';
			}
		}
		for (int index = 0; index < enemyCount; ++index) {
			int x = 0;
			int y = 0;
			int rank = 1;
			if (!(input >> x >> y >> rank) || x < 0 || x >= width || y < 0 || y >= height || rank < 1 ||
				(x >= factoryPosition.x && x < factoryPosition.x + 2 &&
				 y >= factoryPosition.y && y < factoryPosition.y + 2)) {
				throw std::runtime_error("Invalid enemy entry in fixed-level file.");
			}
			Robot enemy(true, Position{x, y});
			while (enemy.data().rank < rank) enemy.rankUp();
			level.enemies.push_back(enemy.data());
		}
		if (number == levelNumber) return level;
	}
	throw std::runtime_error("Requested fixed level was not found.");
}

std::string FixedLevelGenerator::modeName() const { return "fixed"; }




