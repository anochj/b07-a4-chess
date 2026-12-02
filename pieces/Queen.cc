#include "Queen.h"

bool Queen::isValidMovement(const Move& move, const GameState& game) const {
    // Queen can move anywhere vertically
    if (move.end.x == move.start.x) {
        // as long as its not the same starting square
        return (move.end.y != move.start.y);
        // Queen can move anywhere horizontally
    } else if (move.end.y == move.start.y) {
        // as long as its not the same starting square
        return (move.end.x != move.start.x);
        // Queen can move anywhere diagonally
    } else if ((move.end.y - move.start.y) == (move.end.x - move.start.x) || (move.end.y - move.start.y) == -(move.end.x - move.start.x)) {
        // as long as its not the same starting square
        return (move.end.y != move.start.y);
    }
    return false;
}
