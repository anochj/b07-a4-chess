#include "Bishop.h"

bool Bishop::isValidMovement(const Move& move, const GameState& game) const {
    if ((move.end.y - move.start.y) == (move.end.x - move.start.x) || (move.end.y - move.start.y) == -(move.end.x - move.start.x)) {
        return (move.end.x != move.start.x);
    }
    return false;
}