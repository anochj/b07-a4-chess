#pragma once

#include "core/Types.h"
#include "core/UndoState.h"
#include "board/Board.h"
#include <optional>

class GameState {
    Board board;
    Colour currentTurn = WHITE;

    // fields to track the state for castling
    bool canBlackQueenSideCastle = false;
    bool canBlackKingSideCastle = false;
    bool canWhiteQueenSideCastle = false;
    bool canWhiteKingSideCastle = false;

    // tracking en passant moves
    std::optional<Coordinate> enPassantTarget = std::nullopt; // the pawn that did a double push on the previous move

public:
    GameState();
    Colour getCurrentTurn() const;
    void setCurrentTurn(Colour currTurn);
    Board& getBoard();
    const Board& getBoard() const;

    std::optional<Coordinate> getEnPassantTarget() const;
    void setEnPassantTarget(std::optional<Coordinate> target);
    void updateEnPassantTarget(const Move& move, const Board& board);

    bool getCanBlackQueenSideCastle() const;
    bool getCanBlackKingSideCastle() const;
    bool getCanWhiteQueenSideCastle() const;
    bool getCanWhiteKingSideCastle() const;

    void setCanBlackQueenSideCastle(bool move);
    void setCanBlackKingSideCastle(bool move);
    void setCanWhiteQueenSideCastle(bool move);
    void setCanWhiteKingSideCastle(bool move);

    void checkRookCapture(const Move& move, const Board& board);
    void checkRookMovement(const Move& move, const Board& board);
    void checkKingMovement(const Move& move, const Board& board);
    void updateCastlingRights(const Move& move, const Board& board);

    UndoState applyMove(const Move& move);

    UndoState applyUnchecked(const Move &move);
    void undoMove(const Move &move, UndoState &undo);

    void initCastlingRights();

    float evaluate(Colour perspective) const; // method to see who's winning
};
