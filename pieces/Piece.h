#pragma once

#include "core/Types.h"
#include "board/Move.h"
#include <vector>

class GameState;

class Piece {
    Colour colour;
    PieceType type;
    int value; // for the Computer levels

public:
    // Constructor that sets the colour, type and value based on whats given
    Piece(Colour colour, PieceType type, int value) : colour{colour}, type{type}, value{value} {};
    virtual ~Piece() = default;

    // getters
    Colour getColour() const;
    PieceType getType() const;
    int getValue() const;

    // virtual method, each piece will individually implement what can work as a valid movement
    virtual bool isValidMovement(const Move& move, const GameState& game) const = 0;
};
