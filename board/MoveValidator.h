#pragma once

#include "board/Move.h"
#include "core/GameState.h"
#include <vector>

class MoveValidator {
public:
    bool isPathClear(const Move& move, const GameState& game, std::string description) const;

    bool checkKingMovement(const Move& move) const;
    bool checkQueenMovement(const Move& move, const GameState& game) const;
    bool checkRookMovement(const Move& move, const GameState& game) const;
    bool checkBishopMovement(const Move& move, const GameState& game) const;
    bool checkKnightMovement(const Move& move) const;
    bool checkPawnMovement(const Move& move, const GameState& game, Colour currentTurn) const;
    bool checkPawnAttack(const Move& move, Colour currentTurn) const;
    bool checkEnPassant(const Move& move, GameState& game, Colour colour) const;

    Coordinate findKing (const GameState& game, Colour colour) const;
    bool isAttacked (const GameState& game, Coordinate kingPiece, Colour otherColour) const;
    bool isCheckState (const GameState& game, Colour colour) const;
    int numberOfKings(const GameState &game, Colour colour) const;

    bool isCheckmate(GameState& game, Colour colour) const;
    bool isStalemate(GameState& game, Colour colour) const;
    
    bool kingCanCastle(const Move& move, GameState& game) const;
    bool rookCanCastle(const Move& move, GameState& game) const;
    bool canCastle(const Move& move, GameState& game) const;
    
    bool isLegalMove(GameState& game, const Move& move, const Colour& currentTurn) const;
    std::vector <Move> getAllLegalMoves(GameState &game, Colour colour) const;

    bool arePawnsOnEdgeRows(GameState &game) const;
};