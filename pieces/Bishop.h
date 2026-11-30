
#pragma once

#include "Piece.h"

class Bishop : public Piece {
    public:
        Bishop(Colour colour) : Piece (colour, BISHOP){}
};