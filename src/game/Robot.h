#pragma once

#include "RobotData.h"

class Robot {
public:
	explicit Robot(bool enemy = false, Position position = Position{0, 0});
	explicit Robot(const RobotData& data);

	const RobotData& data() const;
	void setPosition(Position position);
	bool isAlive() const;
	void takeDamage(int amount);
	void heal(int amount);
	void addShield(int amount);
	bool spendEnergy(int amount);
	void finishLevel();
	void resetLevelPreservingStatuses();
	void rankUp();

private:
	RobotData data_;
};
