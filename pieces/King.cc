#include "King.h"

bool King::isValidMovement(const Move& move, const GameState& game) const {
    if (move.end.x == move.start.x && move.end.y == move.start.y + 1){
        return true;
    } 
    if (move.end.x == move.start.x && move.end.y == move.start.y - 1){
        return true;
    }
    
    if (move.end.x == move.start.x + 1 && move.end.y == move.start.y){
        return true;
    }

    if (move.end.x == move.start.x - 1 && move.end.y == move.start.y){
        return true;
    }

    if (move.end.x == move.start.x + 1 && move.end.y == move.start.y + 1){
        return true;
    }

    if (move.end.x == move.start.x + 1 && move.end.y == move.start.y - 1){
        return true;
    }

    if (move.end.x == move.start.x - 1 && move.end.y == move.start.y + 1){
        return true;
    }

    if (move.end.x == move.start.x - 1 && move.end.y == move.start.y - 1){
        return true;
    }
    return false;
}