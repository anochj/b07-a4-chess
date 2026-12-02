#include "Pawn.h"
#include "core/GameState.h"

bool Pawn::isValidMovement(const Move& move, const GameState& game) const {
    // first get the colour of the pawn and then account for all possible moves
    Colour currentTurn = getColour();

    Piece* end_object = game.getBoard().getPiece(move.end);
    // white pawn can move up one square as long as there is no piece there
    if (currentTurn == WHITE && move.end.x == move.start.x && move.end.y == move.start.y + 1 && end_object == nullptr) {
        return true;
    }

    // black pawn can move up one square (down in terms of coordinates) as long as there is no piece there
    if (currentTurn == BLACK && move.end.x == move.start.x && move.end.y == move.start.y - 1 && end_object == nullptr) {
        return true;
    }

    // white pawn can move up and right or up and left as long as it is capturing a black piece
    if (currentTurn == WHITE && (move.end.x == move.start.x - 1 || move.end.x == move.start.x + 1) && move.end.y == move.start.y + 1 && end_object != nullptr && end_object->getColour() == BLACK) {
        return true;
    }

    // black pawn can move up and right or up and left (down in terms of coordinates) as long as it is capturing a white piece
    if (currentTurn == BLACK && (move.end.x == move.start.x - 1 || move.end.x == move.start.x + 1) && move.end.y == move.start.y - 1 && end_object != nullptr && end_object->getColour() == WHITE) {
        return true;
    }

    // white pawn can move up two squares if it hasnt moved before (remains of the starting square), as long as there is no piece there and no piece one above it as well
    if (currentTurn == WHITE && move.start.y == 1 && move.end.x == move.start.x && move.end.y == move.start.y + 2 && game.getBoard().getPiece({move.start.x, move.start.y + 1}) == nullptr && end_object == nullptr) {
        return true;
    }

    // black pawn can move up two squares (down in terms of coordinates) if it hasnt moved before (remains of the starting square), as long as there is no piece there and no piece one above it as well
    if (currentTurn == BLACK && move.start.y == 6 && move.end.x == move.start.x && move.end.y == move.start.y - 2 && game.getBoard().getPiece({move.start.x, move.start.y - 1}) == nullptr && end_object == nullptr) {
        return true;
    }

    return false;
}
