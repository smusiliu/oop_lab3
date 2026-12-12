#include "RobotFactory.h"

#include <stdexcept>

RobotFactory::RobotFactory() : RobotFactory(Position{0, 0}, 4) {}

RobotFactory::RobotFactory(Position topLeft, int productionInterval)
	: topLeft_(topLeft), productionInterval_(productionInterval), turnsUntilProduction_(productionInterval) {
	if (productionInterval <= 0) throw std::invalid_argument("Factory interval must be positive.");
}

Position RobotFactory::topLeft() const { return topLeft_; }
int RobotFactory::productionInterval() const { return productionInterval_; }
int RobotFactory::turnsUntilProduction() const { return turnsUntilProduction_; }

void RobotFactory::setTurnsUntilProduction(int turns) {
	if (turns <= 0 || turns > productionInterval_) throw std::invalid_argument("Invalid factory timer.");
	turnsUntilProduction_ = turns;
}

bool RobotFactory::advanceTurn() {
	--turnsUntilProduction_;
	if (turnsUntilProduction_ > 0) return false;
	turnsUntilProduction_ = productionInterval_;
	return true;
}
