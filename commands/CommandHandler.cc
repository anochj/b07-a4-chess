#include <iostream>
#include <string>
#include <sstream>
#include <stdexcept>
#include <optional>
#include <vector>
#include <cctype>

#include "commands/CommandHandler.h"
#include "core/Types.h"
#include "core/Game.h"
#include "board/Move.h"

CommandHandler::CommandHandler(Game& game) : game{game} {};

void CommandHandler::run() {
    std::cout << "Welcome to our B07 Chess game! Enter \"help\" for a list of commands.\n";

    std::string line;
    while (std::getline(std::cin, line)) {
        execute(line);
    }
    game.printScores();
};

PlayerType CommandHandler::parsePlayerType(const std::string& in) {
    if (in == "human") {
        return PlayerType::HUMAN;
    } else if (in == "computer1") {
        return PlayerType::COMPUTER1;
    } else if (in == "computer2") {
        return PlayerType::COMPUTER2;
    } else if (in == "computer3") {
        return PlayerType::COMPUTER3;
    } else if (in == "computer4") {
        return PlayerType::COMPUTER4;
    } else if (in == "computer5") {
        return PlayerType::COMPUTER5;
    } else {
        throw std::invalid_argument(in + " is not a valid player type");
    }
}

PieceType CommandHandler::parsePieceType(char in) {
    switch (in) {
        case 'K':
        case 'k':
            return KING;

        case 'Q':
        case 'q':
            return QUEEN;

        case 'R':
        case 'r':
            return ROOK;

        case 'B':
        case 'b':
            return BISHOP;

        case 'N':
        case 'n':
            return KNIGHT;

        case 'P':
        case 'p':
            return PAWN;

        default:
            throw std::invalid_argument("Invalid piece");
    }
}

std::vector<std::string> CommandHandler::splitIntoWords(const std::string& command) {
    std::istringstream iss{command};
    std::vector<std::string> words;

    std::string temp;
    while (iss >> temp)
        words.push_back(temp);

    return words;
}

void CommandHandler::execute(const std::string& command) {
    std::vector<std::string> args = splitIntoWords(command);

    if (args.size() == 0)
        return;

    std::string cmd = args.front();
    args.erase(args.begin());

    try {
        // help command gets priority
        if (cmd == "help") {
            if (!args.empty())
                throw std::invalid_argument("Expected no arguments.");
            std::cout << "game <white-player> <black-player> : human or computer1-computer5\n";
            std::cout << "move <from> <to> [promotion] : human move\n";
            std::cout << "move : computer move\n";
            std::cout << "setup, with its +, -, =, and done commands\n";
            std::cout << "resign\n";
            std::cout << "undo / redo\n";
            std::cout << "eval / evaluate\n";
            std::cout << "Ctrl + D : exit and print final scores\n";
        }

        if (game.isInSetup()) {
            handleSetup(cmd, args);
            return;
        }

        // handle creating a new game
        if (cmd == "game")
            handleGame(args);
        else if (cmd == "move")
            handleMove(args);
        else if (cmd == "resign") {
            if (!args.empty())
                throw std::invalid_argument("Expected no arguments.");
            handleResignation();
        } else if (cmd == "setup") {
            if (!args.empty())
                throw std::invalid_argument("Expected no arguments.");
            game.startSetup();
            return;
        }
        else if (cmd == "undo") {
            if (!args.empty())
                throw std::invalid_argument("Expected no arguments.");
            game.undoMove();
        }
        else if (cmd == "redo") {
            if (!args.empty())
                throw std::invalid_argument("Expected no arguments.");
            game.redoMove();
        }
        else if (cmd == "eval" || cmd == "evaluate") {
            if (!args.empty())
                throw std::invalid_argument("Expected no arguments.");
            game.printEval();
        }
        else
            throw std::invalid_argument("Unknown command: " + cmd);

    } catch (const std::invalid_argument& error) {
        std::cout << error.what() << '\n';
        if (cmd == "move")
            game.printBoard();
    }
}

void CommandHandler::handleGame(const std::vector<std::string>& args) {
    if (args.size() != 2)
        throw std::invalid_argument("Too many arguments passed. Only 2 expected.");

    PlayerType whiteType = parsePlayerType(args[0]);
    PlayerType blackType = parsePlayerType(args[1]);

    game.startGame(whiteType, blackType);
}

void CommandHandler::handleMove(const std::vector<std::string>& args) {
    // computer move
    if (args.size() == 0) {
        game.makeMove();
        return;
    }

    if (args.size() == 1 || args.size() > 3)
        throw std::invalid_argument("Too few or too many arguments passed. Expected none, or 2 or 3.");

    std::string from = args[0];
    std::string to = args[1];

    std::optional<PieceType> promotion = std::nullopt;

    if (args.size() == 3) {
        if (args[2].size() != 1)
            throw std::invalid_argument("Promotion piece must be Q (Queen), R (Rook), B (Bishop), or N (Knight)");

        promotion = parsePieceType(args[2][0]);
        if (*promotion == KING || *promotion == PAWN)
            throw std::invalid_argument("Promotion piece must be Q (Queen), R (Rook), B (Bishop), or N (Knight)");
    }

    Move move = Move{
        Coordinate(from),
        Coordinate(to),
        promotion,
    };

    game.makeMove(move);
}

void CommandHandler::handleResignation() {
    game.resign();
}

void CommandHandler::handleSetup(
    const std::string& command,
    const std::vector<std::string>& args
) {
    if (command == "+") {
        if (args.size() != 2 || args[0].size() != 1)
            throw std::invalid_argument("Incorrect amount of arguments. Expected 2.");

        char pieceSymbol = args[0][0];
        PieceType type = parsePieceType(pieceSymbol);
        Coordinate coords = Coordinate{args[1]};
        Colour currColour = std::isupper(pieceSymbol) ? WHITE : BLACK;

        game.setupPlace(type, currColour, coords);
    } else if (command == "-") {
        if (args.size() != 1)
            throw std::invalid_argument("Incorrect amount of arguments. Expected 1.");

        Coordinate coords = Coordinate{args[0]};
        game.setupRemove(coords);
    } else if (command == "=") {
        if (args.size() != 1)
            throw std::invalid_argument("Incorrect amount of arguments. Expected 1.");

        // TODO: make it case insensative
        if (args[0] == "white") {
            game.setupTurn(WHITE);
        } else if (args[0] == "black") {
            game.setupTurn(BLACK);
        } else {
            throw std::invalid_argument("Expected black or white.");
        }
    } else if (command == "done") {
        if (args.size() != 0)
            throw std::invalid_argument("Incorrect amount of arguments. Expected none.");

        game.endSetup();
    } else {
        throw std::invalid_argument("Unknown setup command: " + command);
    }
}
