#pragma once

#include "core/GameState.h"
#include "player/Player.h"
#include "core/Types.h"

#include <memory>
#include <string>

class Game {
    bool isSetup = false;
    
    std::unique_ptr<Player> whitePlayer;
    std::unique_ptr<Player> blackPlayer;

    float whiteScore = 0.0;
    float blackScore = 0.0;

    std::unique_ptr<GameState> currentGame;

public:
    void startGame(const PlayerType whiteType, const PlayerType blackType);
    GameState *getGame();

    // setup methods
    bool isInSetup();
    void beginSetup(); // only when match isn't running
    void endSetup(); // checks valid positions

    void setupPlace(PieceType type, Colour colour, Coordinate square);
    void setupRemove(Coordinate square);
    void setupTurn(Colour colour);

    // moves
    void makeMove(); // for computers to make the move
    void makeMove(Move move); // for player to make move
    void resign();


    // display methods
    void printScores();
};