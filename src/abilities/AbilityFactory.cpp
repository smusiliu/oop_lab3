#include "AbilityFactory.h"

#include "AreaStrikeAbility.h"
#include "HealingAbility.h"
#include "RangedStrikeAbility.h"
#include "TeleportAbility.h"

std::unique_ptr<Ability> AbilityFactory::create(int abilityNumber) const {
	switch (abilityNumber) {
	case 1: return std::unique_ptr<Ability>(new AreaStrikeAbility());
	case 2: return std::unique_ptr<Ability>(new RangedStrikeAbility());
	case 3: return std::unique_ptr<Ability>(new HealingAbility());
	case 4: return std::unique_ptr<Ability>(new TeleportAbility());
	default: return std::unique_ptr<Ability>();
	}
}
