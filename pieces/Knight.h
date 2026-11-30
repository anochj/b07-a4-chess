
#pragma once

#include "Piece.h"

class Knight : public Piece {
    public:
        Knight(Colour colour) : Piece (colour, KNIGHT, 3){}
        bool isValidMovement(const Move& move, const GameState& game) const override;
};