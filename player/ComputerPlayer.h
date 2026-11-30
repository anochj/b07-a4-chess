#pragma once 
#include "Player.h"
#include <vector>

class MoveValidator;

class ComputerPlayer : public Player{
    int level;
    //helper functions to make the code look cleaner
    int evaluateMove(GameState& state, const Move& move, MoveValidator& validator);
    Move getBestMove(GameState& state, const std::vector<Move>& potMoves, MoveValidator& validator);
public:
    ComputerPlayer(Colour Colour, int level);
    bool isHuman() const override;
    Move getMove(GameState& state) override;
};