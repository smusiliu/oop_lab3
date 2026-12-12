#pragma once

#include "Position.h"

class RobotFactory {
public:
	RobotFactory();
	RobotFactory(Position topLeft, int productionInterval);

	Position topLeft() const;
	int productionInterval() const;
	int turnsUntilProduction() const;
	void setTurnsUntilProduction(int turns);
	bool advanceTurn();

private:
	Position topLeft_;
	int productionInterval_;
	int turnsUntilProduction_;
};
