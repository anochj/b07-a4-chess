#include "HumanPlayer.h"
#include <stdexcept>

HumanPlayer::HumanPlayer(Colour colour): Player{colour} {}

void HumanPlayer:: setMove(const Move &move){
    pendingMove = move;
}

Move HumanPlayer::getMove(const GameState &state){
    if(!pendingMove.has_value()){
        throw std::runtime_error{"No move has been entered"};

    }

    Move selectedMove = *pendingMove;
    pendingMove.reset();
    return selectedMove;
}
