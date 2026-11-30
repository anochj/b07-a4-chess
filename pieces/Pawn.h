
#pragma once

#include "Piece.h"

class Pawn : public Piece {
    public:
        Pawn(Colour colour) : Piece (colour, PAWN){}
};