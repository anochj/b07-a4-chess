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
    // constructor that allows you to create coordinate in chess notation
    // ex. a1 = {0,0}
    explicit Coordinate(const std::string& chess);
    // operator to compare coordinates
    bool operator==(const Coordinate& other) const = default;
};
