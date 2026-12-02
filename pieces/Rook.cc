#include "Rook.h"

bool Rook::isValidMovement(const Move& move, const GameState& game) const {
    // rook can move anywhere vertically
    if (move.end.x == move.start.x) {
        // as long as its not the same starting square
        return move.end.y != move.start.y;
    }

    // rook can move anywhere horizontally
    if (move.end.y == move.start.y) {
        // as long as its not the same starting square
        return move.end.x != move.start.x;
    }
    return false;
}
