#pragma once

enum Colour {
    WHITE,
    BLACK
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