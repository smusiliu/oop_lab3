#pragma once

#include <string>

#include "LevelData.h"

class LevelGenerator {
public:
	virtual ~LevelGenerator() {}
	virtual LevelData generate(int levelNumber) = 0;
	virtual std::string modeName() const = 0;
};



