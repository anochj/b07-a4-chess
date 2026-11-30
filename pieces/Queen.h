
#pragma once

#include "Piece.h"

class Queen : public Piece {
    public:
        Queen(Colour colour) : Piece (colour, QUEEN, 9){}
        bool isValidMovement(const Move& move, const GameState& game) const override;
};