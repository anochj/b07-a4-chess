#pragma once

#include "Move.h"
#include "Types.h"
class GameState;

class Player {
protected:
    Colour colour;

public:
    Player(Colour colour);

    virtual ~Player();

    virtual Move getMove(GameState& state);
    Colour getColour() const;
    virtual bool isHuman() const = 0;
};
