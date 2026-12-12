#include "AbilityContext.h"

#include <cstdlib>

#include "../game/Robot.h"

AbilityContext::AbilityContext(GameData& state, Position target) : state_(state), target_(target) {}
RobotData& AbilityContext::player() { return state_.player; }
std::vector<RobotData>& AbilityContext::enemies() { return state_.level.enemies; }
LevelData& AbilityContext::level() { return state_.level; }
Position AbilityContext::target() const { return target_; }

int AbilityContext::distanceFromPlayer(Position position) const {
	return std::abs(state_.player.position.x - position.x) + std::abs(state_.player.position.y - position.y);
}

bool AbilityContext::isPassable(Position position) const {
	const Position factory = state_.level.factory.topLeft();
	const bool isFactoryCell = position.x >= factory.x && position.x < factory.x + 2 &&
		position.y >= factory.y && position.y < factory.y + 2;
	return !isFactoryCell && position.y >= 0 && position.y < static_cast<int>(state_.level.rows.size()) &&
		position.x >= 0 && position.x < static_cast<int>(state_.level.rows[position.y].size()) &&
		state_.level.rows[position.y][position.x] != '#';
}

RobotData* AbilityContext::enemyAt(Position position) {
	for (RobotData& enemy : state_.level.enemies) {
		if (enemy.health > 0 && enemy.position.x == position.x && enemy.position.y == position.y) return &enemy;
	}
	return nullptr;
}

bool AbilityContext::spendEnergy(int amount) {
	Robot player(state_.player);
	if (!player.spendEnergy(amount)) return false;
	state_.player = player.data();
	return true;
}

void AbilityContext::applyCellEffect(RobotData& robot, Position position, bool canCollectItem) {
	char& cell = state_.level.rows[position.y][position.x];
	if (cell != 's') return;
	const int effectCount = canCollectItem ? 5 : 4;
	const int effect = std::rand() % effectCount;
	if (effect == 0) ++robot.slowTurns;
	else if (effect == 1) robot.overloaded = true;
	else if (effect == 2) robot.burningTurns += 3;
	else if (effect == 3) robot.shield += 10;
	else ++robot.inventory[std::rand() % 3];
	cell = '.';
}
