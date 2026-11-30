#pragma once

#include "board/Move.h"
#include "core/Types.h"
class GameState;

class Player {
protected:
    Colour colour;

public:
    Player(Colour colour);

    virtual ~Player();

    virtual Move getMove(const GameState &state) = 0;
    
    Colour getColour() const;
};