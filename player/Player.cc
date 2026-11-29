#include "Player.h"

Player::Player(Colour colour) : colour{colour} , wins{0}, loses{0} {}

Player::~Player(){}

Colour Player::getColour() const{
    return colour;
}
//getMove should be implemented in Humanplayer and the other computer players