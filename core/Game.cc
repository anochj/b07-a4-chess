#include "core/Game.h"
#include "player/Player.h"
#include "player/HumanPlayer.h"
#include "player/ComputerPlayer.h"
#include "core/Types.h"
#include "board/MoveValidator.h"
#include "pieces/King.h"
#include "pieces/Queen.h"
#include "pieces/Rook.h"
#include "pieces/Bishop.h"
#include "pieces/Knight.h"
#include "pieces/Pawn.h"
#include "core/UndoState.h"

#include <stdexcept>
#include <iostream>

bool Game::isInSetup() {
    return isSetup;
}

bool Game::isGameRunning() {
    return isRunning;
}

void Game::printScores() {
    std::cout << "Final Score:\n";
    std::cout << "White: " << whiteScore << std::endl;
    std::cout << "Black: " << blackScore << std::endl;
}

void Game::printBoard() {
    if (!currentGame)
        return;
    currentGame->getBoard().display();
}

std::unique_ptr<Player> Game::createPlayer(const PlayerType type, const Colour colour) {
    if (type == PlayerType::HUMAN) {
        return std::make_unique<HumanPlayer>(colour);
    } else if (type == PlayerType::COMPUTER1)
        return std::make_unique<ComputerPlayer>(colour, 1);
    else if (type == PlayerType::COMPUTER2)
        return std::make_unique<ComputerPlayer>(colour, 2);
    else if (type == PlayerType::COMPUTER3)
        return std::make_unique<ComputerPlayer>(colour, 3);
    else if (type == PlayerType::COMPUTER3)
        return std::make_unique<ComputerPlayer>(colour, 3);
    else if (type == PlayerType::COMPUTER4)
        return std::make_unique<ComputerPlayer>(colour, 4);
    else if (type == PlayerType::COMPUTER5)
        return std::make_unique<ComputerPlayer>(colour, 5);
    else {
        throw std::invalid_argument("Computer level not done with implementatoin");
    }
}

void Game::startGame(const PlayerType whiteType, const PlayerType blackType) {
    if (isGameRunning())
        throw std::invalid_argument("Cannot start game. A game is already active.");

    if (isInSetup())
        throw std::invalid_argument("Cannot start game. Finish setup first.");

    if (!currentGame) {
        currentGame = std::make_unique<GameState>();
    }

    history.clear(); // clear the undo/redo history between games

    // creates players
    whitePlayer = createPlayer(whiteType, WHITE);
    blackPlayer = createPlayer(blackType, BLACK);

    isRunning = true;
    currentGame->initCastlingRights(); // sets all the castling flags to default
    currentGame->getBoard().display();

    // prints if anyone is in check or not
    // needed for custom setup
    printStatus();
}

void Game::endGame() {
    if (!isGameRunning())
        throw std::invalid_argument("Cannot end game. No game is running.");

    // frees smart pointers
    currentGame.reset();
    whitePlayer.reset();
    blackPlayer.reset();

    history.clear(); // clear the undo/redo history at the end of the game

    isRunning = false;
}

void Game::resign() {
    if (!isGameRunning())
        throw std::invalid_argument("Cannot resign. No game is running.");

    // increment the score
    Colour currentTurn = currentGame->getCurrentTurn();
    if (currentTurn == WHITE) {
        blackScore++;
    } else {
        whiteScore++;
    }

    std::cout << (currentTurn == WHITE ? "Black" : "White") << " wins!\n";
    endGame();
}

// move method for computers
void Game::makeMove() {
    if (!isGameRunning())
        throw std::invalid_argument("Cannot make move. No game is running.");

    Colour currentColour = currentGame->getCurrentTurn();
    Player* player = currentColour == WHITE ? whitePlayer.get() : blackPlayer.get();

    // make sure the current turn's player is a computer
    if (player->isHuman())
        throw std::invalid_argument("Human player needs input.");

    // get move from the computer, apply it, display board and status
    Move move = player->getMove(*currentGame);


    history.record(
        move, 
        currentGame->applyMove(move) // records and applies the move
    );
    printTurn();
}

// move method for players
void Game::makeMove(const Move move) {
    if (!isGameRunning())
        throw std::invalid_argument("Cannot make move. No game is running.");

    Colour currentColour = currentGame->getCurrentTurn();
    Player* player = currentColour == WHITE ? whitePlayer.get() : blackPlayer.get();

    // make sure the current turn's player is a human
    if (!player->isHuman())
        throw std::invalid_argument("Computer player needs no input.");

    history.record(
        move,
        currentGame->applyMove(move) // record and apply move
    );
    printTurn();
}

void Game::undoMove() {
    if (!isGameRunning())
        throw std::invalid_argument("Can't undo move. No game is running.");

    if (!history.undo(*currentGame))
        throw std::invalid_argument("Can't undo move.");

    printTurn();
}

void Game::redoMove() {
    if (!isGameRunning())
        throw std::invalid_argument("Can't redo move. No game is running.");

    if (!history.redo(*currentGame))
        throw std::invalid_argument("Can't redo move.");

    printTurn();
}

void Game::startSetup() {
    if (isGameRunning())
        throw std::invalid_argument("Cannot setup while game is running.");

    if (!currentGame) {
        currentGame = std::make_unique<GameState>();
    }
    isSetup = true;
}

void Game::endSetup() {
    if (!isInSetup())
        throw std::invalid_argument("Not currently in setup mode, change to setup first.");

    // exactly one king
    MoveValidator validator;
    if (validator.numberOfKings(*currentGame, WHITE) != 1 || validator.numberOfKings(*currentGame, BLACK) != 1)
        throw std::invalid_argument("The board must contain exactly one white king and exactly one black king.");

    // kings can't be in check
    if (validator.isCheckState(*currentGame, WHITE) || validator.isCheckState(*currentGame, BLACK))
        throw std::invalid_argument("The kings cannot be in check.");

    // no edge pawns
    if (validator.arePawnsOnEdgeRows(*currentGame))
        throw std::invalid_argument("Pawns cannot be on the first or last row of the board");

    currentGame->initCastlingRights();

    isSetup = false;
}

std::unique_ptr<Piece> Game::createPiece(const PieceType type, const Colour colour) {
    switch (type) {
        case KING:
            return std::make_unique<King>(colour);
        case QUEEN:
            return std::make_unique<Queen>(colour);
        case ROOK:
            return std::make_unique<Rook>(colour);
        case BISHOP:
            return std::make_unique<Bishop>(colour);
        case KNIGHT:
            return std::make_unique<Knight>(colour);
        case PAWN:
            return std::make_unique<Pawn>(colour);
        default:
            throw std::invalid_argument("Invalid piece type");
    }
}

void Game::setupPlace(const PieceType type, const Colour colour, const Coordinate coord) {
    if (!isInSetup()) {
        throw std::invalid_argument("Not currently in setup mode.");
    }

    Board& board = currentGame->getBoard();

    board.setPiece(createPiece(type, colour), coord);
    board.display();
}

void Game::setupRemove(const Coordinate coord) {
    if (!isInSetup()) {
        throw std::invalid_argument("Not currently in setup mode.");
    }

    Board& board = currentGame->getBoard();

    if (!board.getPiece(coord)) {
        return;
    }

    board.setPiece(nullptr, coord);
    board.display();
}

void Game::setupTurn(const Colour colour) {
    if (!isInSetup()) {
        throw std::invalid_argument("Not currently in setup mode.");
    }

    currentGame->setCurrentTurn(colour);
    std::cout << (colour == WHITE ? "White" : "Black") << " is next to go." << std::endl;
}

void Game::printStatus() {
    if (!isGameRunning())
        return;

    MoveValidator validator;
    Colour currentTurn = currentGame->getCurrentTurn();
    // if checkmate
    if (validator.isCheckmate(*currentGame, currentTurn)) {
        Colour winner = currentTurn == WHITE ? BLACK : WHITE;
        std::cout << "Checkmate! " << (winner == WHITE ? "White" : "Black") << " wins!\n";

        // update score
        if (winner == WHITE)
            whiteScore++;
        else
            blackScore++;

        endGame();
    } else if (validator.isStalemate(*currentGame, currentTurn)) {
        std::cout << "Stalemate!\n";
        whiteScore += 0.5;
        blackScore += 0.5;

        endGame();
    } else if (validator.isCheckState(*currentGame, currentTurn)) {
        std::cout << (currentTurn == WHITE ? "White" : "Black") << " is in check." << std::endl;
    }
}

void Game::printTurn() {
    currentGame->getBoard().display();
    printStatus();
}

void Game::printEval() {
    if (!isGameRunning())
        return;
        
    float eval = currentGame->evaluate(WHITE);
    if (eval == 0) {
        std::cout << "It's a tied game.\n";
    } else if (eval > 0) {
        std::cout << "White has the advantage! (+" << eval << ")\n";
    } else if (eval < 0) {
        std::cout << "Black has the advantage! (" << eval << ")\n";
    }
}