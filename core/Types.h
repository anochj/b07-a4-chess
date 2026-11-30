#pragma once

enum class Colour {
    WHITE,
    BLACK
};

enum class PlayerType {
    HUMAN,
    COMPUTER1,
    COMPUTER2,
    COMPUTER3,
    COMPUTER4,
};

enum class PieceType {
    KING, 
    QUEEN,
    ROOK,
    BISHOP,
    KNIGHT, 
    PAWN,
};

struct Coordinate {
    int x, y;
};