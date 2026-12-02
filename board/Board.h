#pragma once

#include "board/Move.h"
#include "pieces/Piece.h"
#include <memory>

class Board {
    // internal board representation
    // ability to
    std::unique_ptr<Piece> board[8][8];

public:
    Board();
    // piece methods
    Piece* getPiece(Coordinate coord) const;
    void setPiece(std::unique_ptr<Piece> piece, Coordinate coord);
    void movePiece(const Move& move);

    std::unique_ptr<Piece> doMove(const Move& move, std::unique_ptr<Piece>& promotedPawn, bool enPassant);
    void undoMove(const Move& move, std::unique_ptr<Piece> captured, std::unique_ptr<Piece>& promotedPawn, bool enPassant);

    void moveRookForCastle(const Move& move);

    // board methods
    void clearBoard(); // empties all the pieces on the board
    void setUpBoard();
    void display(); // prints the board

    // iterator
    class Iterator {
        const Board* board;
        int index;

    public:
        Iterator(const Board* board, int index);
        Piece* operator*() const;
        Iterator& operator++();
        bool operator!=(const Iterator& other) const;
    };

    Iterator begin() const;
    Iterator end() const;
};
