#include "Piece.h"

Colour Piece::getColour() const {
    return colour;
}

PieceType Piece::getType() const {
    return type;
}

int Piece::getValue() const {
    return value;
}
