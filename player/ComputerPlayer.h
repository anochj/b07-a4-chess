#pragma once
#include "Player.h"
#include <vector>

class ComputerPlayer : public Player {
    int level;
    // helper functions to make the code look cleaner
    int evaluateMove(GameState& state, const Move& move);
    float evaluateBoard(GameState& state);
    float minimax(GameState& state, Colour turn, int depth, float alpha, float beta);
    Move getMinimaxMove(GameState& state, const std::vector<Move>& potMoves, int depth);
    Move getBestMove(GameState& state, const std::vector<Move>& potMoves);

public:
    ComputerPlayer(Colour Colour, int level);
    bool isHuman() const override;
    Move getMove(GameState& state) override;
};
