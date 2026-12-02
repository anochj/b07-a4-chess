#pragma once
#include "Player.h"
#include <optional>

class HumanPlayer : public Player {
public:
    HumanPlayer(Colour colour);

    bool isHuman() const override {
        return true;
    };
};
