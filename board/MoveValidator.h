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
    Coordinate findKing (const GameState& game, Colour colour) const;
    bool isAttacked (const GameState& game, Coordinate kingPiece, Colour otherColour) const;
    bool isCheckState (const GameState& game, Colour colour) const;
    bool isLegalMove(const GameState& game, const Move& move, const Colour& currentTurn) const;
    std::vector <Move> getAllLegalMoves(const GameState &game) const;
};