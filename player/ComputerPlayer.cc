#include "ComputerPlayer.h"
#include "board/MoveValidator.h"
#include <vector>
#include <cstdlib>
#include  <stdexcept>
#include <memory>
#include <utility>

using namespace std;

ComputerPlayer::ComputerPlayer(Colour colour, int level) : Player{colour}, level{level} {}

bool ComputerPlayer::isHuman() const{
    return false;
}


Move ComputerPlayer::getMove(GameState& state){
    MoveValidator validator;
    vector<Move> potMoves = validator.getAllLegalMoves(state, colour); //vector of possible legal moves
    
    if(potMoves.empty())
        throw invalid_argument("No legal moves available."); 

    //different levels below
    if(level == 1){
        int ind =rand()% potMoves.size(); //randomly picks an index from the possible moves
        return potMoves[ind];
    }
    if(level == 2 || level == 3){
        return getBestMove(state, potMoves, validator);
    }
    else{
        throw invalid_argument("Computer level not implemented.");

    }
}

int ComputerPlayer::evaluateMove(GameState& state, const Move& move, MoveValidator& validator){
    int score = 0;
    Board &board = state.getBoard();
    Colour opp = BLACK; //figure out which color we are
    if(colour == WHITE)
        opp = BLACK;
    else{
        opp = WHITE;    
    }

    Piece* own =board.getPiece(move.start);
    Piece* targ = board.getPiece(move.end); // checks if the end of the move has a piece on it or not

    int ownValue = own->getValue();
    if(targ != nullptr)
        score += targ->getValue();

    //enpassant check
    bool enPassant = false;
    if(own->getType() == PAWN && targ == nullptr){
        enPassant = validator.checkEnPassant(move, state, colour);
    }
    if(enPassant)
        score += 1;

    bool attacked = false; //needed for level 3
    if(level == 3)
        attacked = validator.isAttacked(state, move.start, opp);
    
    //temp moves (will not affect the board after)
    unique_ptr<Piece> promotedPawn;
    unique_ptr<Piece> captured = board.doMove(move, promotedPawn, enPassant);

    if(validator.isCheckState(state, opp) == true)
        score +=5;

    if(level == 3){
        bool nowAttack = validator.isAttacked(state, move.end, opp);
        if(nowAttack == true)
            score -= ownValue; //if a move opens an attack then remove from score
        
        else if(attacked == true)
            score += ownValue; //if a move stops an attack add to score
    }

    board.undoMove(move, std::move(captured), promotedPawn, enPassant);

    return score;
    
}

Move ComputerPlayer::getBestMove(GameState& state, const vector<Move>& potMoves, MoveValidator& validator){

    int best = -53029;
    vector<Move> bestMoves;

    for(int i =0; i<potMoves.size(); i++){
        Move move = potMoves[i];
        int score = evaluateMove(state, move, validator);
        if(score > best){
            best = score;
            bestMoves.clear();
            bestMoves.push_back(move);
        }
        else if(score == best)
            bestMoves.push_back(move);
    }
    //randomly choose between the best moves.

    int ind = rand() % bestMoves.size();
    return bestMoves[ind];
}    

