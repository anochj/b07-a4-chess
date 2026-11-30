#include "GameState.h"
#include "board/MoveValidator.h"

GameState::GameState() {
    board.setUpBoard();

    canBlackQueenSideCastle = true;
    canBlackKingSideCastle = true;
    canWhiteQueenSideCastle = true;
    canWhiteKingSideCastle = true;
}

Colour GameState :: getCurrentTurn() const{
    return currentTurn;
}

Board& GameState::getBoard() {
    return board;
}

const Board& GameState::getBoard() const {
    return board;
}

void GameState :: setCurrentTurn(Colour currTurn){
    currentTurn = currTurn;
}

std::optional<Coordinate> GameState::getEnPassantTarget() const{
    return enPassantTarget;
}

void GameState :: setEnPassantTarget(std::optional<Coordinate> target){
    enPassantTarget = target;
}

void GameState :: updateEnPassantTarget(const Move& move, const Board& board){
    Piece* start_piece = board.getPiece(move.start);

    if (start_piece == nullptr){
        setEnPassantTarget(std::nullopt);
        return;
    }

    if (start_piece ->getType() == PAWN && (start_piece ->getColour() == WHITE && move.start.y == 1 && move.end.y == 3)){
        setEnPassantTarget(Coordinate{move.start.x, 2});
        return;
    }

    if (start_piece ->getType() == PAWN && (start_piece ->getColour() == BLACK && move.start.y == 6 && move.end.y == 4)){
        setEnPassantTarget(Coordinate{move.start.x, 5});
        return;
    }

    setEnPassantTarget(std::nullopt);
}

bool GameState :: getCanBlackQueenSideCastle() const{
    return canBlackQueenSideCastle;
}
bool GameState :: getCanBlackKingSideCastle() const{
    return canBlackKingSideCastle;
}
bool GameState :: getCanWhiteQueenSideCastle() const{
    return canWhiteQueenSideCastle;
}
bool GameState :: getCanWhiteKingSideCastle() const{
    return canWhiteKingSideCastle;
}

void GameState :: setCanBlackQueenSideCastle(bool move){
    canBlackQueenSideCastle = move;
}
void GameState :: setCanBlackKingSideCastle(bool move){
    canBlackKingSideCastle = move;
}
void GameState :: setCanWhiteQueenSideCastle(bool move){
    canWhiteQueenSideCastle = move;
}
void GameState :: setCanWhiteKingSideCastle(bool move){
    canWhiteKingSideCastle = move;
}

void GameState::checkRookCapture(const Move& move, const Board& board){
    Piece* capturedPiece = board.getPiece(move.end);

    if (capturedPiece == nullptr){
        return;
    }

    if (capturedPiece ->getType() != ROOK){
        return;
    }

    Colour colour = capturedPiece ->getColour();

    if (colour == WHITE && move.end.x == 0 && move.end.y == 0){
        setCanWhiteQueenSideCastle(false);

    } else if (colour == WHITE && move.end.x == 7 && move.end.y == 0){
        setCanWhiteKingSideCastle(false);

    } else if (colour == BLACK && move.end.x == 0 && move.end.y == 7){
        setCanBlackQueenSideCastle(false);

    } else if  (colour == BLACK && move.end.x == 7 && move.end.y == 7){
        setCanBlackKingSideCastle(false);

    }
}

void GameState::checkRookMovement(const Move& move, const Board& board){
    Piece* start_piece = board.getPiece(move.start);

    if (start_piece == nullptr){
        return;
    }

    if (start_piece ->getType() != ROOK){
        return;
    }

    Colour colour = start_piece ->getColour();

    if (colour == WHITE && move.start.x == 0 && move.start.y == 0){
        setCanWhiteQueenSideCastle(false);

    } else if (colour == WHITE && move.start.x == 7 && move.start.y == 0){
        setCanWhiteKingSideCastle(false);

    } else if (colour == BLACK && move.start.x == 0 && move.start.y == 7){
        setCanBlackQueenSideCastle(false);

    } else if  (colour == BLACK && move.start.x == 7 && move.start.y == 7){
        setCanBlackKingSideCastle(false);

    }
}

void GameState::checkKingMovement(const Move& move, const Board& board){
    Piece* start_piece = board.getPiece(move.start);

    if (start_piece == nullptr){
        return;
    }

    if (start_piece ->getType() != KING){
        return;
    }

    Colour colour = start_piece ->getColour();

    if (colour == WHITE){
        setCanWhiteQueenSideCastle(false);
        setCanWhiteKingSideCastle(false);

    } else if (colour == BLACK){
        setCanBlackQueenSideCastle(false);
        setCanBlackKingSideCastle(false);
    }
}

void GameState::updateCastlingRights(const Move& move, const Board& board){
    checkRookCapture(move, board);
    checkRookMovement(move, board);
    checkKingMovement(move, board);
}
    
void GameState::applyMove(const Move& move) {
    MoveValidator validator;

    // check if the move is legal
    if (!validator.isLegalMove(*this, move, currentTurn))
        throw std::invalid_argument("Cannot make illegal move.");

    Piece* piece = board.getPiece(move.start);
    PieceType type = piece->getType();

    bool isCastling =
        type == KING &&
        move.start.x == 4 &&
        move.start.y == move.end.y &&
        (move.end.x == 2 || move.end.x == 6);

    bool isEnPassant =
        type == PAWN &&
        move.start.x != move.end.x &&
        board.getPiece(move.end) == nullptr;

    updateCastlingRights(move, board);
    updateEnPassantTarget(move, board);

    std::unique_ptr<Piece> promotedPawn;
    board.doMove(move, promotedPawn, isEnPassant);

    if (isCastling) {
        board.moveRookForCastle(move);
    }

    currentTurn = currentTurn == WHITE ? BLACK : WHITE;
}

void GameState::initCastlingRights() {
    Piece *e1 = board.getPiece(Coordinate{"e1"});
    Piece *h1 = board.getPiece(Coordinate{"h1"});
    Piece *a1 = board.getPiece(Coordinate{"a1"});
    canWhiteKingSideCastle =
        e1 && h1 &&
        e1->getColour() == WHITE && e1->getType() == KING &&
        h1->getColour() == WHITE && h1->getType() == ROOK;
    canWhiteQueenSideCastle =
        e1 && a1 &&
        (e1->getColour() == WHITE && e1->getType() == KING) &&
        (a1->getColour() == WHITE && a1->getType() == ROOK);

    Piece *e8 = board.getPiece(Coordinate{"e8"});
    Piece *h8 = board.getPiece(Coordinate{"h8"});
    Piece *a8 = board.getPiece(Coordinate{"a8"});
    canBlackKingSideCastle =
        e8 && h8 &&
        e8->getColour() == BLACK && e8->getType() == KING &&
        h8->getColour() == BLACK && h8->getType() == ROOK;
    canBlackQueenSideCastle =
        e8 && a8 &&
        e8->getColour() == BLACK && e8->getType() == KING &&
        a8->getColour() == BLACK && a8->getType() == ROOK;
}