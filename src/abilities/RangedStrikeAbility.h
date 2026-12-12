#pragma once

#include "Ability.h"

class RangedStrikeAbility : public Ability {
public:
	std::string name() const override;
	int energyCost() const override;
	bool use(AbilityContext& context, int abilityLevel) const override;
};
