
#pragma once

#include "Piece.h"

class Queen : public Piece {
    public:
        Queen(Colour colour) : Piece (colour, QUEEN){}
};