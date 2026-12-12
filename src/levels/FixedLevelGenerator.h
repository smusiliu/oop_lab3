#pragma once

#include <string>
#include "LevelGenerator.h"

class FixedLevelGenerator : public LevelGenerator {
public:
	explicit FixedLevelGenerator(const std::string& filePath);
	LevelData generate(int levelNumber) override;
	std::string modeName() const override;

private:
	std::string filePath_;
};


