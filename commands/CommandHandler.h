#pragma once

#include "core/Game.h"
#include "core/Types.h"

#include <string>
#include <sstream>
#include <vector>

class CommandHandler {
    Game& game;
    bool running = true;

    Coordinate chessToCoordinate(const std::string &chess); // converts something like e4 into x = 4, y = 3

    std::vector<std::string> splitIntoWords(const std::string &command);

    PlayerType parsePlayerType(const std::string &in);
    PieceType parsePieceType(char in);

    void handleMove(const std::vector<std::string> args);
    void handleGame(const std::vector<std::string> args);

public:
    explicit CommandHandler(Game& game);

    void run(); // main input loop
    void execute(const std::string &command); // takes the command line, splits it, then calls appropriate methods
};