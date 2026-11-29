#pragma once
#include "Player.h"
#include <optional>

class HumanPlayer :public Player{
    std::optional<Move> pendingMove;

public:
    HumanPlayer(Colour colour);
    
    void setMove(const Move &move);
    Move getMove(const GameState &state) override;
};