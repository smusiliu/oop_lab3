#pragma once

#include "RandomLevelGenerator.h"

class InfiniteLevelGenerator : public RandomLevelGenerator {
public:
	LevelData generate(int levelNumber) override;
	std::string modeName() const override;
};


