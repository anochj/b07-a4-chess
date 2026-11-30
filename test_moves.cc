#include "core/GameState.h"
#include "board/MoveValidator.h"
#include "pieces/King.h"
#include "pieces/Queen.h"
#include <iostream>
#include <memory>

int main() {
    GameState game;
    MoveValidator validator;

    Board& board = game.getBoard();
    board.clearBoard();

    board.setPiece(std::make_unique<King>(WHITE), {0, 0});
    board.setPiece(std::make_unique<King>(BLACK), {2, 2});
    board.setPiece(std::make_unique<Queen>(BLACK), {1, 1});

    std::cout << "White in check? "
              << validator.isCheckState(game, WHITE) << std::endl;

    std::cout << "White is checkmated? "
              << validator.isCheckmate(game, WHITE) << std::endl;

    return 0;
}