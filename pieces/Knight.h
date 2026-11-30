
#pragma once

#include "Piece.h"

class Knight : public Piece {
    public:
        Knight(Colour colour) : Piece (colour, KNIGHT){}
};