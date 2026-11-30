#pragma once

enum Colour {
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

enum PieceType {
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