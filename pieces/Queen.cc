#include "Queen.h"

bool Queen::isValidMovement(const Move& move, const GameState& game) const {
    if (move.end.x == move.start.x){
        return (move.end.y != move.start.y);
    } else if (move.end.y == move.start.y){
        return (move.end.x != move.start.x);
    } else if ((move.end.y - move.start.y) == (move.end.x - move.start.x) || (move.end.y - move.start.y) == -(move.end.x - move.start.x)) {
        return (move.end.y != move.start.y);
    }
    return false;
}