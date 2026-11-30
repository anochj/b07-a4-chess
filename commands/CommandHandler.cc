#include <iostream>
#include <string>
#include <sstream>
#include <stdexcept>

#include "commands/CommandHandler.h"
#include "core/Types.h"
#include "core/Game.h"

CommandHandler::CommandHandler(Game &game) : game{game} {};

void CommandHandler::run(){
    running = true;

    std::string line;
    while (running && std::getline(std::cin, line)) {
        execute(line);
    }
    game.printScores();
};

Coordinate CommandHandler::chessToCoordinate(const std::string& chess) {
    if (chess.size() != 2)
        throw std::invalid_argument("Chess notation requires only 2 characters");

    int hor = chess[0] - 'a'; // should make it start at 0
    int vert = chess[1] - '1';

    if (0 > hor || hor >= 8) 
        throw std::invalid_argument("Out of range. Only letters from a to h are allowed.");
    if (0 > vert || vert >= 8) 
        throw std::invalid_argument("Out of range. Only ints from 1 to 8 are allowed.");

    return Coordinate{hor, vert};
}

PlayerType CommandHandler::parsePlayerType(const std::string& in) {
    if (in == "human") {
        return PlayerType::HUMAN;
    } else if (in == "computer1") {
        return PlayerType::COMPUTER1;
    } else if (in == "computer2") {
        return PlayerType::COMPUTER2;
    } else if (in == "computer3") {
        return PlayerType::COMPUTER3;
    } else {
        throw std::invalid_argument(in + " is not a valid player type");
    }
}

void CommandHandler::execute(const std::string &command) {
    try {
        std::istringstream words{command};
        std::string cmd;

        if (!(words >> cmd)) return;

        // handle creating a new game
        if (cmd == "game")
            handleGame(words);
        else {
            throw std::invalid_argument("Unknown command: " + cmd);
        }
    } catch (const std::invalid_argument& error) {
        std::cout << error.what() << '\n';
    }
}

void CommandHandler::handleGame(std::istringstream &args) {
    std::string inWhiteType;
    std::string inBlackType;

    args >> inWhiteType;
    args >> inBlackType;

    PlayerType whiteType = parsePlayerType(inWhiteType);
    PlayerType blackType = parsePlayerType(inBlackType);

    game.startGame(whiteType, blackType);
}