#pragma once

#include <string>
#include "GameData.h"

class GameView {
public:
	virtual ~GameView() {}
	virtual void draw(const GameData& state) = 0;
	virtual void switchMode() = 0;
	virtual void message(const std::string& text) = 0;
};
