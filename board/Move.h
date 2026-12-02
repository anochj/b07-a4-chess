#pragma once

#include "core/Types.h"
#include <optional>

struct Move {
    Coordinate start; // cell to move from
    Coordinate end; // cell to move to

    std::optional<PieceType> promotion; // only for pawn promotion

    // operator to compare moves
    bool operator==(const Move& other) const = default;
};
