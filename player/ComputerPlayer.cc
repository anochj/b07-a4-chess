#include "ComputerPlayer.h"
#include "board/MoveValidator.h"
#include "core/Types.h"
#include <vector>
#include <cstdlib>
#include <stdexcept>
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
    else if(level == 2 || level == 3){
        return getBestMove(state, potMoves);
    } else if (level == 4) {
        return getMinimaxMove(state, potMoves, 2);
    } else if (level == 5) {
        return getMinimaxMove(state, potMoves, 4);
    }
    else{
        throw invalid_argument("Computer level not implemented.");
    }
}

int ComputerPlayer::evaluateMove(GameState& state, const Move& move){
    MoveValidator validator;
    int score = 0;
    Board &board = state.getBoard();
    Colour opp = colour == WHITE ? BLACK : WHITE;

    Piece* own = board.getPiece(move.start);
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

    if(validator.isCheckState(state, opp))
        score +=5;

    if(level == 3){
        bool nowAttack = validator.isAttacked(state, move.end, opp);
        if(nowAttack)
            score -= ownValue; //if a move opens an attack then remove from score
        
        else if (attacked)
            score += ownValue; //if a move stops an attack add to score
    }

    board.undoMove(move, std::move(captured), promotedPawn, enPassant);

    return score;
    
}

Move ComputerPlayer::getBestMove(GameState& state, const vector<Move>& potMoves){
    int best = -53029; // small num
    vector<Move> bestMoves;

    for (const Move& move : potMoves) {
        int score = evaluateMove(state, move);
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


// minimax algorithm
float ComputerPlayer::evaluateBoard(GameState& state) {
    float score = 0;
    Board &board = state.getBoard();
    Colour oppColour = colour == WHITE ? BLACK : WHITE;

    // checkmate score & stalemate
    MoveValidator validator;

    // check score boost
    if (validator.isCheckState(state, colour)) {
        score += -2.f;
    } else if (validator.isCheckState(state, oppColour)) {
        score += 2.f;
    }

    // score based on pieces on board
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            Piece *piece = board.getPiece({i, j});
            if (!piece)
                continue;
            Colour pieceColour = piece->getColour();

            // attack modifier
            bool isAttacked = validator.isAttacked(
                state,
                {i, j},
                pieceColour == WHITE ? BLACK : WHITE // attacked by opposite colour
            );

            float attackModifier = isAttacked ? 0.75f : 1.0f;

            int pieceVal = piece->getValue();
            score += (pieceColour == colour ? pieceVal : -pieceVal) * attackModifier;
        }
    }

    return score;
}

float ComputerPlayer::minimax(GameState &state, Colour turn, int depth, float alpha, float beta) {
    Board &board = state.getBoard();
    MoveValidator validator;
    vector<Move> potMoves = validator.getAllLegalMoves(state, turn);

    // no possible moves, either check or something
    if (potMoves.empty()) {
        if (validator.isCheckState(state, turn))
            return turn == colour ? -1000.f : 1000.f;

        return 0.f;
    }

    if (depth <= 0)
        return evaluateBoard(state);

    float score = turn == colour ? -53029 : 53029;

    for (Move move : potMoves) {
        Piece* own = board.getPiece(move.start);
        Piece* targ = board.getPiece(move.end);

        bool enPassant = false;
        if(own->getType() == PAWN && targ == nullptr){
            enPassant = validator.checkEnPassant(move, state, turn);
        }
        
        //temp moves (will not affect the board after)
        unique_ptr<Piece> promotedPawn;
        unique_ptr<Piece> captured = board.doMove(move, promotedPawn, enPassant);

        Colour nextTurn = turn == WHITE ? BLACK : WHITE;
        float evalScore = minimax(state, nextTurn, depth - 1, alpha, beta);

        if (turn == colour) {
            // max
            score = score >= evalScore ? score : evalScore;
            alpha = score >= alpha ? score : alpha;
        } else {
            // min
            score = score <= evalScore ? score : evalScore;
            beta = score <= beta ? score : beta;
        }

        board.undoMove(move, std::move(captured), promotedPawn, enPassant);

        if (alpha >= beta)
            break;
    }

    return score;
}

Move ComputerPlayer::getMinimaxMove(GameState &state, const std::vector<Move> &potMoves, int depth) {
    Board &board = state.getBoard();
    MoveValidator validator;
    Colour opp = colour == WHITE ? BLACK : WHITE;

    float bestScore = -12345678;
    Move bestMove = potMoves[0];

    for (Move move : potMoves) {

        Piece* own = board.getPiece(move.start);
        Piece* targ = board.getPiece(move.end);

        bool enPassant = false;
        if(own->getType() == PAWN && targ == nullptr){
            enPassant = validator.checkEnPassant(move, state, colour);
        }
        
        //temp moves (will not affect the board after)
        unique_ptr<Piece> promotedPawn;
        unique_ptr<Piece> captured = board.doMove(move, promotedPawn, enPassant);

        float moveScore = minimax(state, opp, depth, bestScore, 10000);
        if (moveScore > bestScore) {
            bestScore = moveScore;
            bestMove = move;
        }

        board.undoMove(move, std::move(captured), promotedPawn, enPassant);
    }

    return bestMove;
}