#include "TeleportAbility.h"

#include <algorithm>

#include "AbilityContext.h"

std::string TeleportAbility::name() const { return "Teleport"; }
int TeleportAbility::energyCost() const { return 8; }

bool TeleportAbility::use(AbilityContext& context, int abilityLevel) const {
	const Position destination = context.target();
	if (context.distanceFromPlayer(destination) > 5 || !context.isPassable(destination) ||
		context.enemyAt(destination) != nullptr) return false;
	const int requiredEnergy = std::max(1, this->energyCost() - (abilityLevel - 1) * 2);
	if (!context.spendEnergy(requiredEnergy)) return false;
	context.player().position = destination;
	context.applyCellEffect(context.player(), destination, true);
	return true;
}
