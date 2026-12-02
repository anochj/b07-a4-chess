#pragma once

#include "core/Types.h"
#include "pieces/Piece.h"
#include <optional>
#include <memory>

struct UndoState {
    Colour previousTurn;
    std::optional<Coordinate> previousEnPassant;
    
    bool canPrevBlackQueenSideCastle = false;
    bool canPrevBlackKingSideCastle = false;
    bool canPrevWhiteQueenSideCastle = false;
    bool canPrevWhiteKingSideCastle = false;

    std::unique_ptr<Piece> captured;
    std::unique_ptr<Piece> promotedPawn;

    bool wasCastling;
    bool wasEnPassant;
};