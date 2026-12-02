#include "Bishop.h"

bool Bishop::isValidMovement(const Move& move, const GameState& game) const {
    // if the change in y is equal to the change in x or -x. it is moving in a perefectly diagonal line so its a valid move
    if ((move.end.y - move.start.y) == (move.end.x - move.start.x) || (move.end.y - move.start.y) == -(move.end.x - move.start.x)) {
        // as long as start move and end move isnt the same
        return (move.end.x != move.start.x);
    }
    return false;
}
