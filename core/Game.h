#pragma once

#include "core/GameState.h"
#include "player/Player.h"
#include "core/Types.h"

#include <memory>
#include <string>

class Game {
    std::unique_ptr<Player> whitePlayer;
    std::unique_ptr<Player> blackPlayer;

    float whiteScore = 0.0;
    float blackScore = 0.0;

    std::unique_ptr<GameState> currentGame;

public:
    void startGame(const PlayerType whiteType, const PlayerType blackType);

    void makeMove(); // for computers to make the move
    void makeMove(Move move); // for player to make move

    // display methods
    void printScores();
};