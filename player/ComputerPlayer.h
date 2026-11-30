#pragma once 
#include "Player.h"

class ComputerPlayer : public Player{
    int level;
public:
    ComputerPlayer(Colour Colour, int level);
    bool isHuman() const override;
    Move getMove(GameState& state) override;
};