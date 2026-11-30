
#pragma once

#include "Piece.h"

class Rook : public Piece {
    public:
        Rook(Colour colour) : Piece (colour, ROOK){}
};