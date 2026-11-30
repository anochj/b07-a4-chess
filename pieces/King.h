
#pragma once

#include "Piece.h"

class King : public Piece {
    public:
        King(Colour colour) : Piece (colour, KING){}
};