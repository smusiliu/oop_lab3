#pragma once

#include "DifficultyModifier.h"

class DifficultyModifiers {
public:
	DifficultyModifiers() : mask_(0u) {}

	bool has(DifficultyModifier modifier) const {
		return (mask_ & static_cast<unsigned int>(modifier)) != 0u;
	}

	void set(DifficultyModifier modifier, bool active) {
		const unsigned int value = static_cast<unsigned int>(modifier);
		if (active) mask_ |= value;
		else mask_ &= ~value;
	}

	unsigned int toMask() const { return mask_; }

	void fromMask(unsigned int mask) { mask_ = mask; }

	bool isValid() const {
		const unsigned int validMask =
			static_cast<unsigned int>(DifficultyModifier::OneAbilityPerTurn) |
			static_cast<unsigned int>(DifficultyModifier::ApplyRandomStatusEachTurn) |
			static_cast<unsigned int>(DifficultyModifier::PreserveStatusesBetweenLevels) |
			static_cast<unsigned int>(DifficultyModifier::DisableAbilityUpgrades);
		return (mask_ & ~validMask) == 0u;
	}

	bool isEmpty() const { return mask_ == 0u; }

private:
	unsigned int mask_;
};
