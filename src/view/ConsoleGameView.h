#pragma once

#include <iosfwd>
#include "GameView.h"

class ConsoleGameView : public GameView {
public:
	explicit ConsoleGameView(std::ostream& output);
	void draw(const GameData& state) override;
	void switchMode() override;
	void message(const std::string& text) override;

private:
	std::ostream& output_;
	int displayMode_;
};
