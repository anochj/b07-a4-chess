#include "Player.h"

Player::Player(Colour colour) : colour{colour} {}

Player::~Player() {}

Colour Player::getColour() const {
    return colour;
}

#include <stdexcept>

Move Player::getMove(GameState& state) {
    throw std::invalid_argument("This player can't make a move by themselves.");
}

// getMove should be implemented in Humanplayer and the other computer players
