#include "Rook.h"

bool Rook::isValidMovement(const Move& move, const GameState& game) const {
    if (move.end.x == move.start.x) {
        return move.end.y != move.start.y;
    }
    if (move.end.y == move.start.y) {
        return move.end.x != move.start.x;
    }
    return false;
}