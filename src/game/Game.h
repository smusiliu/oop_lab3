#pragma once

#include <algorithm>
#include <cstdlib>
#include <memory>
#include <string>
#include <vector>

#include "AbilityContext.h"
#include "AbilityFactory.h"
#include "CommandInput.h"
#include "DifficultyModifier.h"
#include "GameView.h"
#include "Robot.h"
#include "SaveManager.h"

template <class LevelProvider, int LevelCount, class ViewType>
class Game {
public:
	Game(LevelProvider provider, const GameData& initialState)
		: provider_(provider), state_(initialState), finished_(false), won_(false) {}

	void run(CommandInput& input, ViewType& view, SaveManager& saves, const std::string& savePath) {
		if (allAbilitiesMissing()) chooseInitialAbility(input, view);
		while (!finished_) {
			view.draw(state_);
			const GameCommand command = input.readCommand();
			const bool commandHandled = handle(command, view, saves, savePath);
			if (allEnemiesDefeated() && !finished_) advanceLevel(view);
			if (commandHandled) continue;
			finishTurn(view);
			if (!playerAlive()) {
				finished_ = true;
				won_ = false;
			}
			if (allEnemiesDefeated() && !finished_) advanceLevel(view);
		}
		view.draw(state_);
		view.message(won_ ? "You completed the game." : "Game ended.");
	}

private:
	bool handle(const GameCommand& command, ViewType& view, SaveManager& saves,
		const std::string& savePath) {
		switch (command.type) {
		case GameCommand::Type::MoveUp: movePlayer(0, -1, view); return true;
		case GameCommand::Type::MoveDown: movePlayer(0, 1, view); return true;
		case GameCommand::Type::MoveLeft: movePlayer(-1, 0, view); return true;
		case GameCommand::Type::MoveRight: movePlayer(1, 0, view); return true;
		case GameCommand::Type::UseAbility: useAbility(command.selection, command.target, view); return true;
		case GameCommand::Type::UseItem: useItem(command.selection, view); return true;
		case GameCommand::Type::SwitchView: view.switchMode(); return true;
		case GameCommand::Type::Save: {
			std::string error;
			view.message(saves.save(savePath, state_, error) ? "Game saved." : error);
			return true;
		}
		case GameCommand::Type::Load: {
			GameData candidate = state_;
			std::string error;
			if (saves.load(savePath, candidate, error) && candidate.mode == provider_.modeName() &&
				(LevelCount == 0 || candidate.levelNumber <= LevelCount)) {
					state_ = candidate;
					view.message("Game loaded.");
			} else {
				view.message(error.empty() ? "Save belongs to a different game mode." : error);
			}
			return true;
		}
		case GameCommand::Type::Upgrade: chooseUpgrade(command.selection, view); return true;
		case GameCommand::Type::ReturnToMenu: finished_ = true; won_ = false; return true;
		case GameCommand::Type::Invalid: view.message("Unknown command."); return true;
		case GameCommand::Type::Wait: return false;
		}
		return true;
	}

	void movePlayer(int dx, int dy, ViewType& view) {
		if (state_.movementUsedThisTurn) {
			view.message("Movement has already been used this turn.");
			return;
		}
		state_.movementUsedThisTurn = true;
		if (state_.player.slowTurns > 0) {
			--state_.player.slowTurns;
			view.message("Slowdown prevents movement.");
			return;
		}
		for (int step = 0; step < state_.player.speed; ++step) {
			const Position destination{state_.player.position.x + dx, state_.player.position.y + dy};
			if (!isPassable(destination)) break;
			bool metEnemy = false;
			for (RobotData& enemy : state_.level.enemies) {
				if (enemy.health > 0 && samePosition(enemy.position, destination)) {
					attackEnemy(enemy, view);
					metEnemy = true;
					break;
				}
			}
			if (metEnemy) break;
			state_.player.position = destination;
			AbilityContext context(state_, destination);
			context.applyCellEffect(state_.player, destination, true);
			if (state_.player.health <= 0) break;
		}
	}

	void useAbility(int selected, Position target, ViewType& view) {
		const int index = selected - 1;
		if (index < 0 || index >= 4 || state_.player.abilityLevels[index] == 0) {
			view.message("That ability is not available.");
			return;
		}
		if (state_.modifiers.has(DifficultyModifier::OneAbilityPerTurn) && state_.abilityUsedThisTurn) {
			view.message("This difficulty allows one ability use per turn.");
			return;
		}
		if (state_.player.overloaded) {
			state_.player.overloaded = false;
			view.message("Overload blocks this attempt.");
			return;
		}
		std::unique_ptr<Ability> ability = abilityFactory_.create(selected);
		if (!ability) {
			view.message("That ability number is not valid.");
			return;
		}
		std::vector<bool> enemiesAlive;
		for (const RobotData& enemy : state_.level.enemies) enemiesAlive.push_back(enemy.health > 0);
		AbilityContext context(state_, target);
		if (!ability->use(context, state_.player.abilityLevels[index])) {
			view.message("The ability cannot be used on this target or with current energy.");
			return;
		}
		state_.abilityUsedThisTurn = true;
		for (std::size_t enemyIndex = 0; enemyIndex < enemiesAlive.size(); ++enemyIndex) {
			if (enemiesAlive[enemyIndex] && state_.level.enemies[enemyIndex].health == 0) awardExperience(view);
		}
	}

	void useItem(int selected, ViewType& view) {
		if (selected < 1 || selected > 3 || state_.player.inventory[selected - 1] <= 0) {
			view.message("Item is not available.");
			return;
		}
		--state_.player.inventory[selected - 1];
		if (selected == 1) state_.player.health = std::min(state_.player.maximumHealth, state_.player.health + 20);
		else if (selected == 2) state_.player.energy = std::min(state_.player.maximumEnergy, state_.player.energy + 10);
		else {
			state_.player.attackBoost += 3;
			state_.player.attackBoostTurns += 3;
			state_.player.attackBoostFresh = true;
		}
	}

	void finishTurn(ViewType& view) {
		state_.movementUsedThisTurn = false;
		state_.abilityUsedThisTurn = false;
		++state_.turnNumber;
		if (state_.modifiers.has(DifficultyModifier::ApplyRandomStatusEachTurn)) applyRandomPlayerStatus();
		state_.player.energy = std::min(state_.player.maximumEnergy, state_.player.energy + 3);
		if (state_.player.attackBoostTurns > 0) {
			if (!state_.player.attackBoostFresh) {
				--state_.player.attackBoostTurns;
				if (state_.player.attackBoostTurns == 0) state_.player.attackBoost = 0;
			} else {
				state_.player.attackBoostFresh = false;
			}
		}
		if (state_.player.burningTurns > 0) {
			state_.player.health = std::max(0, state_.player.health - 4);
			--state_.player.burningTurns;
		}
		for (RobotData& enemy : state_.level.enemies) {
			if (enemy.health <= 0) continue;
			if (enemy.burningTurns > 0) {
				damageEnemy(enemy, 4, view);
				--enemy.burningTurns;
			}
			if (enemy.health <= 0) continue;
			moveEnemy(enemy);
		}
		if (state_.level.factory.advanceTurn()) produceFactoryRobot();
	}

	void moveEnemy(RobotData& enemy) {
		const int dx = state_.player.position.x - enemy.position.x;
		const int dy = state_.player.position.y - enemy.position.y;
		if (std::abs(dx) + std::abs(dy) == 1) {
			Robot player(state_.player);
			player.takeDamage(enemy.attack);
			state_.player = player.data();
			return;
		}
		Position destination = enemy.position;
		if (std::abs(dx) >= std::abs(dy)) destination.x += dx > 0 ? 1 : -1;
		else destination.y += dy > 0 ? 1 : -1;
		if (isPassable(destination) && enemyAt(destination) == nullptr &&
			!samePosition(destination, state_.player.position)) {
			enemy.position = destination;
			AbilityContext context(state_, destination);
			context.applyCellEffect(enemy, destination, false);
		}
	}

	void produceFactoryRobot() {
		const Position factory = state_.level.factory.topLeft();
		const Position candidates[] = {
			Position{factory.x - 1, factory.y}, Position{factory.x + 2, factory.y},
			Position{factory.x, factory.y - 1}, Position{factory.x, factory.y + 2}
		};
		for (const Position position : candidates) {
			if (!isPassable(position) || samePosition(position, state_.player.position) || enemyAt(position)) continue;
			Robot enemy(true, position);
			while (enemy.data().rank < state_.level.difficulty) enemy.rankUp();
			RobotData producedEnemy = enemy.data();
			producedEnemy.attack += state_.difficulty - 1;
			state_.level.enemies.push_back(producedEnemy);
			return;
		}
	}

	void attackEnemy(RobotData& enemy, ViewType& view) {
		const int damage = state_.player.attack + state_.player.attackBoost;
		damageEnemy(enemy, damage, view);
	}

	void damageEnemy(RobotData& enemy, int damage, ViewType& view) {
		const int absorbed = std::min(damage, enemy.shield);
		enemy.shield -= absorbed;
		const bool wasAlive = enemy.health > 0;
		enemy.health = std::max(0, enemy.health - damage + absorbed);
		if (wasAlive && enemy.health == 0) awardExperience(view);
	}

	void awardExperience(ViewType& view) {
		state_.player.experience += 10;
		while (state_.player.experience >= state_.player.experienceToRankUp) {
			state_.player.experience -= state_.player.experienceToRankUp;
			++state_.player.pendingRankUps;
			Robot player(state_.player);
			player.rankUp();
			state_.player = player.data();
			view.message("Rank increased. Use the upgrade command to choose an ability.");
		}
	}

	void advanceLevel(ViewType& view) {
		if (LevelCount != 0 && state_.levelNumber >= LevelCount) {
			finished_ = true;
			won_ = true;
			return;
		}
		++state_.levelNumber;
		Robot player(state_.player);
		if (!state_.modifiers.has(DifficultyModifier::PreserveStatusesBetweenLevels)) player.finishLevel();
		else player.resetLevelPreservingStatuses();
		state_.player = player.data();
		state_.movementUsedThisTurn = false;
		state_.abilityUsedThisTurn = false;
		state_.level = provider_.generate(state_.levelNumber);
		state_.level.applyGameDifficulty(state_.difficulty);
		view.message("Entering level " + std::to_string(state_.levelNumber) + ".");
	}

	void chooseInitialAbility(CommandInput& input, ViewType& view) {
		view.message("Choose starting ability (use the configured upgrade key, then 1-4).");
		while (allAbilitiesMissing()) {
			const GameCommand command = input.readCommand();
			if (command.type == GameCommand::Type::ReturnToMenu) {
				finished_ = true;
				return;
			}
			if (command.type == GameCommand::Type::Upgrade && command.selection >= 1 && command.selection <= 4) {
				state_.player.abilityLevels[command.selection - 1] = 1;
			} else {
				view.message("Select an ability with the configured upgrade key.");
			}
		}
	}

	void chooseUpgrade(int selected, ViewType& view) {
		if (state_.player.pendingRankUps == 0) {
			view.message("There is no pending rank upgrade.");
			return;
		}
		if (selected < 1 || selected > 4) {
			view.message("Choose an ability number from 1 to 4.");
			return;
		}
		if (state_.modifiers.has(DifficultyModifier::DisableAbilityUpgrades)) {
			view.message("Ability upgrades are disabled by this difficulty modifier.");
			return;
		}
		if (state_.player.abilityLevels[selected - 1] == 0) state_.player.abilityLevels[selected - 1] = 1;
		else if (state_.player.abilityLevels[selected - 1] == 20) {
			view.message("This ability has reached its maximum level.");
			return;
		} else ++state_.player.abilityLevels[selected - 1];
		--state_.player.pendingRankUps;
	}

	bool allAbilitiesMissing() const {
		for (int level : state_.player.abilityLevels) if (level > 0) return false;
		return true;
	}

	void applyRandomPlayerStatus() {
	const int selectedStatus = std::rand() % 4;
	if (selectedStatus == 0) ++state_.player.slowTurns;
	else if (selectedStatus == 1) state_.player.overloaded = true;
	else if (selectedStatus == 2) state_.player.burningTurns += 2;
	else state_.player.shield += 5;
	}

	bool allEnemiesDefeated() const {
		for (const RobotData& enemy : state_.level.enemies) if (enemy.health > 0) return false;
		return true;
	}

	bool playerAlive() const { return state_.player.health > 0; }
	bool isPassable(Position position) const {
		const Position factory = state_.level.factory.topLeft();
		const bool isFactoryCell = position.x >= factory.x && position.x < factory.x + 2 &&
			position.y >= factory.y && position.y < factory.y + 2;
		return !isFactoryCell && position.y >= 0 && position.y < static_cast<int>(state_.level.rows.size()) &&
			position.x >= 0 && position.x < static_cast<int>(state_.level.rows[position.y].size()) &&
			state_.level.rows[position.y][position.x] != '#';
	}
	RobotData* enemyAt(Position position) {
		for (RobotData& enemy : state_.level.enemies) {
			if (enemy.health > 0 && samePosition(enemy.position, position)) return &enemy;
		}
		return nullptr;
	}
	bool samePosition(Position first, Position second) const {
		return first.x == second.x && first.y == second.y;
	}
	LevelProvider provider_;
	GameData state_;
	AbilityFactory abilityFactory_;
	bool finished_;
	bool won_;
};
