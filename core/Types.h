#pragma once
#include <string>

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
    COMPUTER5,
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
    Coordinate(int x, int y) : x{x}, y{y} {};
    explicit Coordinate(const std::string &chess);
};