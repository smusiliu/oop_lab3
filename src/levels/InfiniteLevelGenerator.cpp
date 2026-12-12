#include "InfiniteLevelGenerator.h"

LevelData InfiniteLevelGenerator::generate(int levelNumber) {
	return RandomLevelGenerator::generate(levelNumber);
}

std::string InfiniteLevelGenerator::modeName() const { return "infinite"; }


