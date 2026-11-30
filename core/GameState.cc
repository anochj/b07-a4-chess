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

void GameState :: setEnPassantTarget(std::optional<Coordinate> target){
    enPassantTarget = target;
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
    
