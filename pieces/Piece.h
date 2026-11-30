
#pragma once

#include "core/Types.h"
#include "board/Move.h"
#include <vector>

class GameState;

class Piece {
    Colour colour;
    PieceType type;

public:
    Piece(Colour colour, PieceType type) : colour{colour}, type{type} {};
    virtual ~Piece() = default;

    // getters
    Colour getColour() const;
    PieceType getType() const;

    virtual bool isValidMovement(const Move& move, const GameState& game) const = 0;
};
