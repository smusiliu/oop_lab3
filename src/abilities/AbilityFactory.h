#pragma once

#include <memory>

#include "Ability.h"

class AbilityFactory {
public:
	std::unique_ptr<Ability> create(int abilityNumber) const;
};
