#include "AreaStrikeAbility.h"

#include "AbilityContext.h"
#include "../game/Robot.h"

std::string AreaStrikeAbility::name() const { return "Area strike"; }
int AreaStrikeAbility::energyCost() const { return 5; }

bool AreaStrikeAbility::use(AbilityContext& context, int abilityLevel) const {
	if (!context.spendEnergy(energyCost())) return false;
	for (RobotData& enemy : context.enemies()) {
		if (enemy.health <= 0 || context.distanceFromPlayer(enemy.position) > abilityLevel) continue;
		Robot target(enemy);
		target.takeDamage(8);
		enemy = target.data();
		if (enemy.health > 0) enemy.overloaded = true;
	}
	return true;
}
