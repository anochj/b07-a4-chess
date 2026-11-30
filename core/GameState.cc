#include "GameState.h"

GameState :: GameState (){
    board.setUpBoard();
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
    
