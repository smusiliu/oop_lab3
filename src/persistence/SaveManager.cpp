#include "SaveManager.h"

#include <fstream>
#include <istream>
#include <ostream>

bool SaveManager::save(const std::string& path, const GameData& state, std::string& error) const {
	if (!isValid(state)) {
		error = "Current game data is invalid.";
		return false;
	}
	std::ofstream output(path.c_str(), std::ios::trunc);
	if (!output) {
		error = "Could not open save file for writing.";
		return false;
	}
	output << "ROBOT_GAME_SAVE 3\n" << state.mode << '\n'
		<< state.levelNumber << ' ' << state.turnNumber << ' '
		<< state.movementUsedThisTurn << ' ' << state.difficulty << ' '
		<< state.modifiers.toMask() << ' ' << state.abilityUsedThisTurn << '\n';
	writeRobot(output, state.player);
	output << state.level.number << ' ' << state.level.difficulty << ' '
		<< state.level.rows.size() << ' ' << (state.level.rows.empty() ? 0 : state.level.rows[0].size())
		<< ' ' << state.level.enemies.size() << '\n';
	const Position factoryPosition = state.level.factory.topLeft();
	output << factoryPosition.x << ' ' << factoryPosition.y << ' '
		<< state.level.factory.productionInterval() << ' '
		<< state.level.factory.turnsUntilProduction() << '\n';
	for (const std::string& row : state.level.rows) output << row << '\n';
	for (const RobotData& enemy : state.level.enemies) writeRobot(output, enemy);
	if (!output) {
		error = "Failed while writing save file.";
		return false;
	}
	error.clear();
	return true;
}

bool SaveManager::load(const std::string& path, GameData& state, std::string& error) const {
	std::ifstream input(path.c_str());
	if (!input) {
		error = "Could not open save file.";
		return false;
	}
	GameData candidate = {};
	std::string signature;
	int version = 0;
	if (!(input >> signature >> version) || signature != "ROBOT_GAME_SAVE" || version != 3) {
		error = "Save file header or version is invalid.";
		return false;
	}
	int movementUsedThisTurn = 0;
	int modifiersMask = 0;
	int abilityUsedThisTurn = 0;
	if (!(input >> candidate.mode >> candidate.levelNumber >> candidate.turnNumber
		>> movementUsedThisTurn >> candidate.difficulty >> modifiersMask >> abilityUsedThisTurn) ||
		(movementUsedThisTurn != 0 && movementUsedThisTurn != 1) ||
		modifiersMask < 0 ||
		(abilityUsedThisTurn != 0 && abilityUsedThisTurn != 1) ||
		!readRobot(input, candidate.player)) {
		error = "Save file header or player data is invalid.";
		return false;
	}
	candidate.modifiers.fromMask(static_cast<unsigned int>(modifiersMask));
	candidate.movementUsedThisTurn = movementUsedThisTurn != 0;
	candidate.abilityUsedThisTurn = abilityUsedThisTurn != 0;
	int height = 0;
	int width = 0;
	int enemyCount = 0;
	int factoryX = 0;
	int factoryY = 0;
	int factoryInterval = 0;
	int factoryTimer = 0;
	if (!(input >> candidate.level.number >> candidate.level.difficulty >> height >> width >> enemyCount) ||
		height < 5 || height > 30 || width < 5 || width > 30 || enemyCount < 0 || enemyCount > 20) {
		error = "Saved level dimensions or enemy count are invalid.";
		return false;
	}
	if (!(input >> factoryX >> factoryY >> factoryInterval >> factoryTimer) ||
		factoryX < 0 || factoryY < 0 || factoryX + 1 >= width || factoryY + 1 >= height ||
		factoryInterval <= 0 || factoryTimer <= 0 || factoryTimer > factoryInterval) {
		error = "Saved factory data is invalid.";
		return false;
	}
	candidate.level.factory = RobotFactory(Position{factoryX, factoryY}, factoryInterval);
	candidate.level.factory.setTurnsUntilProduction(factoryTimer);
	candidate.level.rows.clear();
	for (int rowIndex = 0; rowIndex < height; ++rowIndex) {
		std::string row;
		if (!(input >> row) || static_cast<int>(row.size()) != width) {
			error = "Saved map row is invalid.";
			return false;
		}
		candidate.level.rows.push_back(row);
	}
	candidate.level.enemies.clear();
	for (int enemyIndex = 0; enemyIndex < enemyCount; ++enemyIndex) {
		RobotData enemy;
		if (!readRobot(input, enemy)) {
			error = "Saved enemy data is invalid.";
			return false;
		}
		candidate.level.enemies.push_back(enemy);
	}
	input >> std::ws;
	if (input.peek() != std::char_traits<char>::eof()) {
		error = "Unexpected data after the saved game.";
		return false;
	}
	if (!isValid(candidate)) {
		error = "Save data failed validation.";
		return false;
	}
	state = candidate;
	error.clear();
	return true;
}

void SaveManager::writeRobot(std::ostream& output, const RobotData& robot) const {
	output << robot.position.x << ' ' << robot.position.y << ' '
		<< robot.health << ' ' << robot.maximumHealth << ' ' << robot.attack << ' ' << robot.speed << ' '
		<< robot.attackBoost << ' ' << robot.attackBoostTurns << ' ' << robot.attackBoostFresh << ' '
		<< robot.energy << ' ' << robot.maximumEnergy << ' ' << robot.rank << ' '
		<< robot.experience << ' ' << robot.experienceToRankUp << ' ' << robot.pendingRankUps << ' '
		<< robot.slowTurns << ' ' << robot.burningTurns << ' ' << robot.shield << ' '
		<< robot.overloaded << '\n';
	for (int level : robot.abilityLevels) output << level << ' ';
	output << '\n';
	for (int count : robot.inventory) output << count << ' ';
	output << '\n';
}

bool SaveManager::readRobot(std::istream& input, RobotData& robot) const {
	int attackBoostFresh = 0;
	int overloaded = 0;
	if (!(input >> robot.position.x >> robot.position.y >> robot.health >> robot.maximumHealth >>
		robot.attack >> robot.speed >> robot.attackBoost >> robot.attackBoostTurns >> attackBoostFresh >>
		robot.energy >> robot.maximumEnergy >> robot.rank >> robot.experience >> robot.experienceToRankUp >>
		robot.pendingRankUps >> robot.slowTurns >> robot.burningTurns >> robot.shield >> overloaded) ||
		(attackBoostFresh != 0 && attackBoostFresh != 1) || (overloaded != 0 && overloaded != 1)) {
		return false;
	}
	robot.attackBoostFresh = attackBoostFresh != 0;
	robot.overloaded = overloaded != 0;
	for (int& level : robot.abilityLevels) if (!(input >> level)) return false;
	for (int& count : robot.inventory) if (!(input >> count)) return false;
	return true;
}

bool SaveManager::isValid(const GameData& state) const {
	if ((state.mode != "fixed" && state.mode != "random" && state.mode != "infinite") ||
		state.levelNumber < 1 || state.turnNumber < 0 || state.difficulty < 1 || state.difficulty > 3 ||
		!state.modifiers.isValid() || (state.difficulty == 1 && !state.modifiers.isEmpty()) ||
		state.level.rows.size() < 5 ||
		state.level.rows.size() > 30 || state.level.rows[0].size() < 5 || state.level.rows[0].size() > 30 ||
		state.level.enemies.size() > 20) return false;
	const int width = static_cast<int>(state.level.rows[0].size());
	const int height = static_cast<int>(state.level.rows.size());
	const auto validRobot = [width, height](const RobotData& robot) {
		if (robot.position.x < 0 || robot.position.x >= width || robot.position.y < 0 || robot.position.y >= height ||
			robot.maximumHealth <= 0 || robot.health < 0 || robot.health > robot.maximumHealth ||
			robot.attack <= 0 || robot.speed <= 0 || robot.attackBoost < 0 || robot.attackBoostTurns < 0 || robot.maximumEnergy <= 0 || robot.energy < 0 || robot.energy > robot.maximumEnergy ||
			robot.rank <= 0 || robot.experience < 0 || robot.experienceToRankUp <= 0 ||
			robot.experience >= robot.experienceToRankUp || robot.pendingRankUps < 0 || robot.slowTurns < 0 ||
			robot.burningTurns < 0 || robot.shield < 0) return false;
		for (int level : robot.abilityLevels) if (level < 0 || level > 20) return false;
		for (int count : robot.inventory) if (count < 0 || count > 99) return false;
		return true;
	};
	if (!validRobot(state.player) || state.player.health == 0 || state.level.number != state.levelNumber ||
		state.level.difficulty < 1) return false;
	const Position factory = state.level.factory.topLeft();
	if (factory.x < 0 || factory.y < 0 || factory.x + 1 >= width || factory.y + 1 >= height ||
		state.level.factory.productionInterval() <= 0 || state.level.factory.turnsUntilProduction() <= 0 ||
		state.level.factory.turnsUntilProduction() > state.level.factory.productionInterval()) return false;
	for (const std::string& row : state.level.rows) {
		if (static_cast<int>(row.size()) != width) return false;
		for (char cell : row) if (cell != '.' && cell != '#' && cell != 's') return false;
	}
	if (state.level.rows[state.player.position.y][state.player.position.x] == '#') return false;
	if (state.player.position.x >= factory.x && state.player.position.x < factory.x + 2 &&
		state.player.position.y >= factory.y && state.player.position.y < factory.y + 2) return false;
	std::vector<Position> enemyPositions;
	for (const RobotData& enemy : state.level.enemies) {
		if (!validRobot(enemy) || state.level.rows[enemy.position.y][enemy.position.x] == '#') return false;
		if (enemy.position.x >= factory.x && enemy.position.x < factory.x + 2 &&
			enemy.position.y >= factory.y && enemy.position.y < factory.y + 2) return false;
		if (enemy.position.x == state.player.position.x && enemy.position.y == state.player.position.y) return false;
		for (const Position existing : enemyPositions) {
			if (existing.x == enemy.position.x && existing.y == enemy.position.y) return false;
		}
		enemyPositions.push_back(enemy.position);
	}
	return true;
}
