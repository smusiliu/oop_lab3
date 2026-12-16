#pragma once

enum class DifficultyModifier : unsigned int {
	OneAbilityPerTurn = 1u,
	ApplyRandomStatusEachTurn = 2u,
	PreserveStatusesBetweenLevels = 4u,
	DisableAbilityUpgrades = 8u
};
