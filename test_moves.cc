#include "core/GameState.h"
#include "board/MoveValidator.h"
#include "pieces/King.h"
#include "pieces/Bishop.h"
#include "pieces/Rook.h"
#include <iostream>
#include <memory>

int main() {
    GameState game;
    MoveValidator validator;

    Board& board = game.getBoard();
    board.clearBoard();

    board.setPiece(std::make_unique<King>(WHITE), {4, 0});
    board.setPiece(std::make_unique<King>(BLACK), {0, 7});
    board.setPiece(std::make_unique<Bishop>(WHITE), {2, 2});
    board.setPiece(std::make_unique<Rook>(BLACK), {4, 7});

    std::cout << "White currently in check? "
              << validator.isCheckState(game, WHITE) << std::endl;

    Move block = {{2, 2}, {4, 4}};

    std::cout << "Can bishop block check? "
              << validator.isLegalMove(game, block, WHITE) << std::endl;

    return 0;
}