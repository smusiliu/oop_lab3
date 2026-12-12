#pragma once

#include <iosfwd>
#include <map>
#include <string>

#include "GameView.h"

class FileConfiguredGameView : public GameView {
public:
	explicit FileConfiguredGameView(std::ostream& output, const std::string& configPath);
	void draw(const GameData& state) override;
	void switchMode() override;
	void message(const std::string& text) override;

private:
	bool loadSymbols(const std::string& path);
	void useDefaultSymbols();
	void drawCell(char symbol);

	std::ostream& output_;
	int displayMode_;
	std::map<char, std::string> symbols_;
	std::map<char, std::string> colors_;
};
