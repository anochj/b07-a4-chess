
#pragma once

#include "Piece.h"

class Rook : public Piece {
    public:
        Rook(Colour colour) : Piece (colour, ROOK){}
        bool isValidMovement(const Move& move, const GameState& game) const override;
};