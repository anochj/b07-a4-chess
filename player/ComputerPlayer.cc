#include "ComputerPlayer.h"
#include "board/MoveValidator.h"
#include <vector>
#include <cstdlib>
#include  <stdexcept>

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
    Board &board = state.getBoard();

    Colour opp = BLACK; //figure out which color we are
    if(colour == BLACK){
        opp = WHITE;
    }
    

}
