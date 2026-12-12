#include "HealingAbility.h"

#include <algorithm>

#include "AbilityContext.h"
#include "../game/Robot.h"

std::string HealingAbility::name() const { return "Healing"; }
int HealingAbility::energyCost() const { return 4; }

bool HealingAbility::use(AbilityContext& context, int abilityLevel) const {
	if (!context.spendEnergy(energyCost())) return false;
	Robot player(context.player());
	const int healing = 15 + (abilityLevel - 1) * 5;
	const int excess = std::max(0, player.data().health + healing - player.data().maximumHealth);
	player.heal(healing);
	player.addShield(excess);
	context.player() = player.data();
	return true;
}
