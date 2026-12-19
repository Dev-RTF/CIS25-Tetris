#include "Player.h"
#include <string>

Player::Player() {
    score = 0;
}

void Player::addPoints(int points) { score += points; }

int Player::getScore() { return score; }

void Player::setName(std::string name) { this->name = name; }

std::string Player::getName() { return name; }