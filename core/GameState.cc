#include "core/GameState.h"
#include "board/MoveValidator.h"
#include "core/UndoState.h"

// constructor that calls the method to set up the board from board and sets all the default castling values to true because no piece has been moved yet
GameState::GameState() {
    board.setUpBoard();

    canBlackQueenSideCastle = true;
    canBlackKingSideCastle = true;
    canWhiteQueenSideCastle = true;
    canWhiteKingSideCastle = true;
}

// returns the currentTurn
Colour GameState::getCurrentTurn() const {
    return currentTurn;
}

// returns a reference to the board
Board& GameState::getBoard() {
    return board;
}

// returns a const reference to the board
const Board& GameState::getBoard() const {
    return board;
}

// sets the turn based on the value given
void GameState::setCurrentTurn(Colour currTurn) {
    currentTurn = currTurn;
}

// returns the enpassant target
std::optional<Coordinate> GameState::getEnPassantTarget() const {
    return enPassantTarget;
}

// sets the enpassant target based on the given values
void GameState::setEnPassantTarget(std::optional<Coordinate> target) {
    enPassantTarget = target;
}

// updates the piece that piece that can be captures by enpassant
void GameState::updateEnPassantTarget(const Move& move, const Board& board) {
    Piece* start_piece = board.getPiece(move.start);

    // if there is no piece being moved that enPassant can't happen
    if (start_piece == nullptr) {
        setEnPassantTarget(std::nullopt);
        return;
    }

    // if a white pawn was just double pushed, then the square it skipped over is the target of enPassant (the black piece moves there after capturing the pawn)
    if (start_piece->getType() == PAWN && (start_piece->getColour() == WHITE && move.start.y == 1 && move.end.y == 3)) {
        setEnPassantTarget(Coordinate{move.start.x, 2});
        return;
    }

    // if a black pawn was just double pushed, then the square it skipped over is the target of enPassant (the white piece moves there after capturing the pawn)
    if (start_piece->getType() == PAWN && (start_piece->getColour() == BLACK && move.start.y == 6 && move.end.y == 4)) {
        setEnPassantTarget(Coordinate{move.start.x, 5});
        return;
    }

    // if the most recent move wasn't a double pushed pawn then enPassant cant happen
    setEnPassantTarget(std::nullopt);
}

// returns if each of the 4 rooks can castle with the king of its colour
bool GameState::getCanBlackQueenSideCastle() const {
    return canBlackQueenSideCastle;
}

bool GameState::getCanBlackKingSideCastle() const {
    return canBlackKingSideCastle;
}

bool GameState::getCanWhiteQueenSideCastle() const {
    return canWhiteQueenSideCastle;
}

bool GameState::getCanWhiteKingSideCastle() const {
    return canWhiteKingSideCastle;
}

// sets if each of the 4 rooks can castle with the king of its colour
void GameState::setCanBlackQueenSideCastle(bool move) {
    canBlackQueenSideCastle = move;
}

void GameState::setCanBlackKingSideCastle(bool move) {
    canBlackKingSideCastle = move;
}

void GameState::setCanWhiteQueenSideCastle(bool move) {
    canWhiteQueenSideCastle = move;
}

void GameState::setCanWhiteKingSideCastle(bool move) {
    canWhiteKingSideCastle = move;
}

// sets the rook castling right to false if a rook was captured at its starting position
void GameState::checkRookCapture(const Move& move, const Board& board) {
    Piece* capturedPiece = board.getPiece(move.end);

    // if no piece was captured then we don't do anything
    if (capturedPiece == nullptr) {
        return;
    }

    // if the captured piece wasn't a rook then we don't do anything
    if (capturedPiece->getType() != ROOK) {
        return;
    }

    Colour colour = capturedPiece->getColour();

    // if the white rook at (0,0) was captured then there is a chance it didn't move but its captured so it can't castle anymore
    if (colour == WHITE && move.end.x == 0 && move.end.y == 0) {
        setCanWhiteQueenSideCastle(false);

        // if the white rook at (7,0) was captured then there is a chance it didn't move but its captured so it can't castle anymore
    } else if (colour == WHITE && move.end.x == 7 && move.end.y == 0) {
        setCanWhiteKingSideCastle(false);

        // if the black rook at (0,7) was captured then there is a chance it didn't move but its captured so it can't castle anymore
    } else if (colour == BLACK && move.end.x == 0 && move.end.y == 7) {
        setCanBlackQueenSideCastle(false);

        // if the black rook at (7,7) was captured then there is a chance it didn't move but its captured so it can't castle anymore
    } else if (colour == BLACK && move.end.x == 7 && move.end.y == 7) {
        setCanBlackKingSideCastle(false);
    }
}

// sets the rook castling right to false if a rook moved from its starting position
void GameState::checkRookMovement(const Move& move, const Board& board) {
    Piece* start_piece = board.getPiece(move.start);

    // if no piece was moved then a rook wasn't moved either
    if (start_piece == nullptr) {
        return;
    }

    // if a non-rook wasnt moved then we skip
    if (start_piece->getType() != ROOK) {
        return;
    }

    Colour colour = start_piece->getColour();

    // if a white rook was moved from {0,0}, that top left rook can no longer castle because either it was the one moved or it was moved/captured before
    if (colour == WHITE && move.start.x == 0 && move.start.y == 0) {
        setCanWhiteQueenSideCastle(false);

        // if a white rook was moved from {7,0}, that top left rook can no longer castle because either it was the one moved or it was moved/captured before
    } else if (colour == WHITE && move.start.x == 7 && move.start.y == 0) {
        setCanWhiteKingSideCastle(false);

        // if a black rook was moved from {0,7}, that top left rook can no longer castle because either it was the one moved or it was moved/captured before
    } else if (colour == BLACK && move.start.x == 0 && move.start.y == 7) {
        setCanBlackQueenSideCastle(false);

        // if a black rook was moved from {7,7}, that top left rook can no longer castle because either it was the one moved or it was moved/captured before
    } else if (colour == BLACK && move.start.x == 7 && move.start.y == 7) {
        setCanBlackKingSideCastle(false);
    }
}

// checks if the king moved and sets
void GameState::checkKingMovement(const Move& move, const Board& board) {
    Piece* start_piece = board.getPiece(move.start);

    // if no piece was moved then a rook wasn't moved either
    if (start_piece == nullptr) {
        return;
    }

    // if a non-king was moved then we can skip
    if (start_piece->getType() != KING) {
        return;
    }

    Colour colour = start_piece->getColour();

    // if the white king moved set the castling rights of both white rooks to false
    if (colour == WHITE) {
        setCanWhiteQueenSideCastle(false);
        setCanWhiteKingSideCastle(false);

        // if the black king moved set the castling rights of both black rooks to false
    } else if (colour == BLACK) {
        setCanBlackQueenSideCastle(false);
        setCanBlackKingSideCastle(false);
    }
}

// call all three functions that check if a rook was captured or a king/rook moved
void GameState::updateCastlingRights(const Move& move, const Board& board) {
    checkRookCapture(move, board);
    checkRookMovement(move, board);
    checkKingMovement(move, board);
}

UndoState GameState::applyMove(const Move& move) {
    MoveValidator validator;
    if (!validator.isLegalMove(*this, move, currentTurn))
        throw std::invalid_argument("Cannot make illegal move.");

    return applyUnchecked(move);
}

UndoState GameState::applyUnchecked(const Move& move) {
    PieceType type = board.getPiece(move.start)->getType();

    // create a undo state to save what we did
    UndoState undoState{
        .previousTurn = currentTurn,
        .previousEnPassant = enPassantTarget,
        .canPrevBlackQueenSideCastle = canBlackQueenSideCastle,
        .canPrevBlackKingSideCastle = canBlackKingSideCastle,
        .canPrevWhiteQueenSideCastle = canWhiteQueenSideCastle,
        .canPrevWhiteKingSideCastle = canWhiteKingSideCastle,
        .captured = nullptr,
        .promotedPawn = nullptr,
        .wasCastling =
            type == KING &&
            move.start.x == 4 &&
            move.start.y == move.end.y &&
            (move.end.x == 2 || move.end.x == 6),
        .wasEnPassant =
            type == PAWN &&
            move.start.x != move.end.x &&
            board.getPiece(move.end) == nullptr
    };

    updateCastlingRights(move, board);
    updateEnPassantTarget(move, board);

    undoState.captured = board.doMove(
        move, undoState.promotedPawn, undoState.wasEnPassant
    );

    if (undoState.wasCastling)
        board.moveRookForCastle(move);

    currentTurn = currentTurn == WHITE ? BLACK : WHITE;
    return undoState;
}

void GameState::undoMove(const Move& move, UndoState& undo) {
    // put rook back into original square
    if (undo.wasCastling) {
        int rookFrom = move.end.x == 6 ? 5 : 3;
        int rookTo = move.end.x == 6 ? 7 : 0;

        board.movePiece({
            {rookFrom, move.start.y},
            {rookTo, move.start.y},
            std::nullopt
        });
    }

    // restore the move
    board.undoMove(
        move,
        std::move(undo.captured),
        undo.promotedPawn,
        undo.wasEnPassant
    );

    // update states
    currentTurn = undo.previousTurn;
    enPassantTarget = undo.previousEnPassant;

    // update the castling rights
    canBlackQueenSideCastle = undo.canPrevBlackQueenSideCastle;
    canBlackKingSideCastle = undo.canPrevBlackKingSideCastle;
    canWhiteQueenSideCastle = undo.canPrevWhiteQueenSideCastle;
    canWhiteKingSideCastle = undo.canPrevWhiteKingSideCastle;
}

void GameState::initCastlingRights() {
    Piece* e1 = board.getPiece(Coordinate{"e1"});
    Piece* h1 = board.getPiece(Coordinate{"h1"});
    Piece* a1 = board.getPiece(Coordinate{"a1"});
    canWhiteKingSideCastle =
        e1 && h1 &&
        e1->getColour() == WHITE && e1->getType() == KING &&
        h1->getColour() == WHITE && h1->getType() == ROOK;
    canWhiteQueenSideCastle =
        e1 && a1 &&
        (e1->getColour() == WHITE && e1->getType() == KING) &&
        (a1->getColour() == WHITE && a1->getType() == ROOK);

    Piece* e8 = board.getPiece(Coordinate{"e8"});
    Piece* h8 = board.getPiece(Coordinate{"h8"});
    Piece* a8 = board.getPiece(Coordinate{"a8"});
    canBlackKingSideCastle =
        e8 && h8 &&
        e8->getColour() == BLACK && e8->getType() == KING &&
        h8->getColour() == BLACK && h8->getType() == ROOK;
    canBlackQueenSideCastle =
        e8 && a8 &&
        e8->getColour() == BLACK && e8->getType() == KING &&
        a8->getColour() == BLACK && a8->getType() == ROOK;
}

float GameState::evaluate(Colour perspective) const {
    float score = 0;
    const Board& board = getBoard();
    Colour oppColour = perspective == WHITE ? BLACK : WHITE;

    // checkmate score & stalemate
    MoveValidator validator;

    // check score boost
    if (validator.isCheckState(*this, perspective)) {
        score += -2.f;
    } else if (validator.isCheckState(*this, oppColour)) {
        score += 2.f;
    }

    // score based on pieces on board
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            Piece* piece = board.getPiece({i, j});
            if (!piece)
                continue;
            Colour pieceColour = piece->getColour();

            // attack modifier
            bool isAttacked = validator.isAttacked(
                *this,
                {i, j},
                pieceColour == WHITE ? BLACK : WHITE // attacked by opposite colour
            );

            float attackModifier = isAttacked ? 0.75f : 1.0f;

            int pieceVal = piece->getValue();
            score += (pieceColour == perspective ? pieceVal : -pieceVal) * attackModifier;
        }
    }

    return score;
}