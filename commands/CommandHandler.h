#pragma once

#include "core/Game.h"
#include "core/Types.h"

#include <string>;
#include <sstream>;

class CommandHandler {
    Game& game;
    bool running = true;

    Coordinate chessToCoordinate(const std::string &chess); // converts something like e4 into x = 4, y = 3

    void handleMove(std::istringstream &args);
    void handleGame(std::istringstream &args);
    PlayerType parsePlayerType(const std::string &in);

public:
    explicit CommandHandler(Game& game);

    void run(); // main input loop
    void execute(const std::string &command); // takes the command line, splits it, then calls appropriate methods
};