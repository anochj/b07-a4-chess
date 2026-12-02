#include "Knight.h"

bool Knight::isValidMovement(const Move& move, const GameState& game) const {
    if ((move.end.y - move.start.y == 2) && (move.end.x - move.start.x == 1)) {
        return true;
    }
    if ((move.end.y - move.start.y == 2) && (move.end.x - move.start.x == -1)) {
        return true;
    } else if ((move.end.y - move.start.y == 1) && (move.end.x - move.start.x == 2)) {
        return true;
    } else if ((move.end.y - move.start.y == 1) && (move.end.x - move.start.x == -2)) {
        return true;
    } else if ((move.end.y - move.start.y == -1) && (move.end.x - move.start.x == -2)) {
        return true;
    } else if ((move.end.y - move.start.y == -1) && (move.end.x - move.start.x == 2)) {
        return true;
    } else if ((move.end.y - move.start.y == -2) && (move.end.x - move.start.x == -1)) {
        return true;
    } else if ((move.end.y - move.start.y == -2) && (move.end.x - move.start.x == 1)) {
        return true;
    }
    return false;
}
