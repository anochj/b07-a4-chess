#include "Player.h"

Player::Player(Colour colour) : colour{colour} {}

Player::~Player(){}

Colour Player::getColour() const{
    return colour;
}
//getMove should be implemented in Humanplayer and the other computer players