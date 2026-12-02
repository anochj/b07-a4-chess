#include "Types.h"
#include <stdexcept>

// so you can create a coordinate from chess notation
// ex. a1 = {0, 0}
Coordinate::Coordinate(const std::string& chess) {
    if (chess.size() != 2)
        throw std::invalid_argument("Chess notation requires only 2 characters");

    x = chess[0] - 'a'; // should make it start at 0
    y = chess[1] - '1';

    if (0 > x || x >= 8)
        throw std::invalid_argument("Out of range. Only letters from a to h are allowed.");
    if (0 > y || y >= 8)
        throw std::invalid_argument("Out of range. Only ints from 1 to 8 are allowed.");
}
