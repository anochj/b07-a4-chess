
#pragma once

#include "Piece.h"

class Bishop : public Piece {
    public:
        Bishop(Colour colour) : Piece (colour, BISHOP, 3){}
        bool isValidMovement(const Move& move, const GameState& game) const override;
};