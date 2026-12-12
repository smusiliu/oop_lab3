#include "Robot.h"

#include <algorithm>
#include <stdexcept>

Robot::Robot(bool enemy, Position position) {
	data_.position = position;
	data_.health = enemy ? 30 : 60;
	data_.maximumHealth = data_.health;
	data_.attack = enemy ? 4 : 7;
	data_.speed = enemy ? 1 : 2;
	data_.attackBoost = 0;
	data_.attackBoostTurns = 0;
	data_.attackBoostFresh = false;
	data_.energy = 20;
	data_.maximumEnergy = 20;
	data_.rank = 1;
	data_.experience = 0;
	data_.experienceToRankUp = enemy ? 20 : 10;
	data_.pendingRankUps = 0;
	data_.slowTurns = 0;
	data_.burningTurns = 0;
	data_.shield = 0;
	data_.overloaded = false;
	data_.abilityLevels.fill(0);
	data_.inventory.fill(0);
}

Robot::Robot(const RobotData& data) : data_(data) {
	if (data_.maximumHealth <= 0 || data_.health < 0 || data_.health > data_.maximumHealth ||
		data_.speed <= 0 || data_.maximumEnergy <= 0 || data_.energy < 0 || data_.energy > data_.maximumEnergy ||
		data_.rank <= 0 || data_.experience < 0 || data_.experienceToRankUp <= 0 ||
		data_.experience >= data_.experienceToRankUp || data_.pendingRankUps < 0 ||
		data_.shield < 0 || data_.slowTurns < 0 || data_.burningTurns < 0 ||
		data_.attackBoost < 0 || data_.attackBoostTurns < 0) {
		throw std::invalid_argument("Invalid robot data.");
	}
}

const RobotData& Robot::data() const { return data_; }
void Robot::setPosition(Position position) { data_.position = position; }
bool Robot::isAlive() const { return data_.health > 0; }

void Robot::takeDamage(int amount) {
	if (amount <= 0 || !isAlive()) return;
	const int absorbed = std::min(amount, data_.shield);
	data_.shield -= absorbed;
	data_.health = std::max(0, data_.health - (amount - absorbed));
}

void Robot::heal(int amount) {
	if (amount > 0 && isAlive()) data_.health = std::min(data_.maximumHealth, data_.health + amount);
}

void Robot::addShield(int amount) {
	if (amount > 0) data_.shield += amount;
}

bool Robot::spendEnergy(int amount) {
	if (amount <= 0 || amount > data_.energy) return false;
	data_.energy -= amount;
	return true;
}

void Robot::finishLevel() {
	data_.position = Position{0, 0};
	data_.energy = data_.maximumEnergy;
	data_.slowTurns = 0;
	data_.burningTurns = 0;
	data_.shield = 0;
	data_.overloaded = false;
	data_.attackBoost = 0;
	data_.attackBoostTurns = 0;
	data_.attackBoostFresh = false;
}

void Robot::resetLevelPreservingStatuses() {
	data_.position = Position{0, 0};
	data_.energy = data_.maximumEnergy;
	data_.attackBoost = 0;
	data_.attackBoostTurns = 0;
	data_.attackBoostFresh = false;
}

void Robot::rankUp() {
	++data_.rank;
	data_.maximumHealth += 10;
	data_.health = std::min(data_.maximumHealth, data_.health + 10);
	data_.attack += 2;
	data_.maximumEnergy += 5;
	data_.energy = data_.maximumEnergy;
	data_.experienceToRankUp += 5;
}





