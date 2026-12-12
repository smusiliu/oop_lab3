#pragma once

#include "Position.h"

struct GameCommand {
	enum class Type {
		MoveUp,
		MoveDown,
		MoveLeft,
		MoveRight,
		Wait,
		UseAbility,
		UseItem,
		Save,
		Load,
		SwitchView,
		Upgrade,
		ReturnToMenu,
		Invalid
	};

	Type type;
	int selection;
	Position target;
};
