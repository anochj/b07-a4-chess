#pragma once

#include "core/GameState.h"
#include "player/Player.h"
#include "core/Types.h"
#include "core/UndoHistory.h"

#include <memory>
#include <string>

class Game {
    bool isSetup = false;
    bool isRunning = false;

    std::unique_ptr<Player> whitePlayer;
    std::unique_ptr<Player> blackPlayer;

    float whiteScore = 0.0;
    float blackScore = 0.0;

    std::unique_ptr<GameState> currentGame;
    UndoHistory history;

    std::unique_ptr<Player> createPlayer(const PlayerType type, const Colour colour);
    std::unique_ptr<Piece> createPiece(const PieceType type, const Colour colour);

    void endGame(); // clears the players and currentGame

public:
    void startGame(const PlayerType whiteType, const PlayerType blackType);

    // setup methods
    bool isInSetup();
    void startSetup(); // only when match isn't running
    void endSetup(); // checks valid positions

    void setupPlace(const PieceType type, const Colour colour, const Coordinate coord);
    void setupRemove(const Coordinate coord);
    void setupTurn(const Colour colour);

    // moves
    void makeMove(); // for computers to make the move
    void makeMove(const Move move); // for player to make move
    void resign();
    void undoMove();
    void redoMove();

    bool isGameRunning();

    // display methods
    void printTurn(); // displays board and printsStatus()
    void printScores();
    void printStatus(); // prints check, checkmate or stalemate and ends game
    void printBoard();
    void printEval(); // prints who is winning
};
