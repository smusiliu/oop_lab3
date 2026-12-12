#include "RangedStrikeAbility.h"

#include "AbilityContext.h"
#include "../game/Robot.h"

std::string RangedStrikeAbility::name() const { return "Ranged strike"; }
int RangedStrikeAbility::energyCost() const { return 7; }

bool RangedStrikeAbility::use(AbilityContext& context, int abilityLevel) const {
	RobotData* target = context.enemyAt(context.target());
	if (target == nullptr || context.distanceFromPlayer(context.target()) > 3) return false;
	if (!context.spendEnergy(energyCost())) return false;
	Robot enemy(*target);
	enemy.takeDamage(12 + (abilityLevel - 1) * 5);
	*target = enemy.data();
	if (target->health > 0) target->burningTurns += 3;
	return true;
}
