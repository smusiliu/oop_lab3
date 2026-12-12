#pragma once

#include <string>

class AbilityContext;

class Ability {
public:
	virtual ~Ability() {}
	virtual std::string name() const = 0;
	virtual int energyCost() const = 0;
	virtual bool use(AbilityContext& context, int abilityLevel) const = 0;
};
