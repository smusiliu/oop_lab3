#pragma once

#include "GameData.h"

class AbilityContext {
public:
	AbilityContext(GameData& state, Position target);
	RobotData& player();
	std::vector<RobotData>& enemies();
	LevelData& level();
	Position target() const;
	int distanceFromPlayer(Position position) const;
	bool isPassable(Position position) const;
	RobotData* enemyAt(Position position);
	bool spendEnergy(int amount);
	void applyCellEffect(RobotData& robot, Position position, bool canCollectItem);

private:
	GameData& state_;
	Position target_;
};
