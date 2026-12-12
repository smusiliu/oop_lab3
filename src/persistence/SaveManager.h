#pragma once

#include <iosfwd>
#include <string>

#include "GameData.h"

class SaveManager {
public:
	bool save(const std::string& path, const GameData& state, std::string& error) const;
	bool load(const std::string& path, GameData& state, std::string& error) const;

private:
	void writeRobot(std::ostream& output, const RobotData& robot) const;
	bool readRobot(std::istream& input, RobotData& robot) const;
	bool isValid(const GameData& state) const;
};
