#pragma once

#include <random>
#include "LevelGenerator.h"

class RandomLevelGenerator : public LevelGenerator {
public:
	RandomLevelGenerator();
	LevelData generate(int levelNumber) override;
	std::string modeName() const override;

protected:
	std::mt19937 random_;
};


