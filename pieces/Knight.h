
#pragma once

#include "Piece.h"

class Knight : public Piece {
    public:
        Knight(Colour colour) : Piece (colour, KNIGHT){}
        bool isValidMovement(const Move& move, const GameState& game) const override;
};