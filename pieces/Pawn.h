
#pragma once

#include "Piece.h"

class Pawn : public Piece {
    public:
        Pawn(Colour colour) : Piece (colour, PAWN, 1){}
        bool isValidMovement(const Move& move, const GameState& game) const override;
};