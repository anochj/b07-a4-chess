#pragma once

enum Colour {
    WHITE,
    BLACK
};

enum PlayerType {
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