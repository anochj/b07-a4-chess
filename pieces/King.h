
#pragma once

#include "Piece.h"

class King : public Piece {
    public:
        King(Colour colour) : Piece (colour, KING, 100){}
        bool isValidMovement(const Move& move, const GameState& game) const override;
};