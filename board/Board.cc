#include "Board.h"
#include <iostream>
#include "pieces/Pawn.h"
#include "pieces/Rook.h"
#include "pieces/Knight.h"
#include "pieces/Bishop.h"
#include "pieces/Queen.h"
#include "pieces/King.h"

Board::Board() { }

//returns the pointer of the piece at the given coordinate
Piece* Board :: getPiece(Coordinate coord) const{
    return board [coord.x][coord.y].get();
}

//takes the piece's unique pointer and gives ownership to the given coordinate 
void Board :: setPiece(std::unique_ptr<Piece> piece, Coordinate coord){
    board[coord.x][coord.y] = std::move(piece);
}

//takes the piece's unique pointer and gives ownership to the new given coordinate 
void Board :: movePiece(const Move &move){
    board[move.end.x][move.end.y] = std::move(board[move.start.x][move.start.y]);
}

std::unique_ptr<Piece> Board :: doMove(const Move& move, std::unique_ptr<Piece>& promotedPawn, bool enPassant){
    //if the current move is enpassant, move the attacking piece and return the captured piece which is the piece to the left or right
    if (enPassant){
        std::unique_ptr<Piece> captured = std::move(board[move.end.x][move.start.y]);
        movePiece(move);
        return captured; 
    }

    //for any non passant move, the captured piece is the end of move so you set that and move the original piece to the end
    std::unique_ptr<Piece> captured = std::move(board[move.end.x][move.end.y]);
    movePiece(move);

    //checks if a promotion value was provided 
    if (move.promotion.has_value()){
        Colour colour = board [move.end.x][move.end.y]->getColour();
        //keeps track of the pawn that just got promoted in case undo is required
        promotedPawn = std::move(board[move.end.x][move.end.y]);

        //changes the pawn for the promotion piece of the users choice
        if (move.promotion.value() == QUEEN){
            setPiece(std::make_unique<Queen>(colour), {move.end.x, move.end.y});
        } else if (move.promotion.value() == BISHOP){
            setPiece(std::make_unique<Bishop>(colour), {move.end.x, move.end.y});
        } else if (move.promotion.value() == KNIGHT){
            setPiece(std::make_unique<Knight>(colour), {move.end.x, move.end.y});
        } else if (move.promotion.value() == ROOK){
            setPiece(std::make_unique<Rook>(colour), {move.end.x, move.end.y});
        }
    
    }
    
    return captured;
}

void Board :: undoMove(const Move& move, std::unique_ptr<Piece> captured, std::unique_ptr<Piece>& promotedPawn, bool enPassant){
    if (enPassant){
        movePiece({move.end, move.start});
        setPiece(std::move(captured), {move.end.x, move.start.y});
        return;
    }

    movePiece({move.end, move.start});

    if (move.promotion.has_value()){
        setPiece(std::move(promotedPawn), move.start);
    }

    setPiece(std::move(captured), move.end);
}

void Board :: moveRookForCastle(const Move& move){
    //since castling is only done by moving the king, rook must be done manually
    if (move.end.x == 6){
        //if you move the king from x slot 4 to 6, then the rook moves from 7 to 5
        movePiece ({{7, move.start.y}, {5, move.start.y}});
    } else if (move.end.x == 2) {
        //if you move the king from x slot 4 to 2, then the rook moves from 0 to 3
        movePiece ({{0, move.start.y}, {3, move.start.y}});
    }
}

void Board :: clearBoard(){
    for (int i = 0; i < 8; i++){
        for (int j = 0; j < 8; j++){
            board [i][j].reset();
        }
    }

}

void Board :: setUpBoard(){
    //add all the pawns to the board
    for (int i = 0; i < 8; i++){
        setPiece(std::make_unique<Pawn>(WHITE), {i, 1});
        setPiece(std::make_unique<Pawn>(BLACK), {i, 6});
    }

    //add the 4 rooks
    setPiece(std::make_unique<Rook>(WHITE), {0, 0});
    setPiece(std::make_unique<Rook>(BLACK), {0, 7});
    setPiece(std::make_unique<Rook>(WHITE), {7, 0});
    setPiece(std::make_unique<Rook>(BLACK), {7, 7});

     //add the 4 knights
    setPiece(std::make_unique<Knight>(WHITE), {1, 0});
    setPiece(std::make_unique<Knight>(BLACK), {1, 7});
    setPiece(std::make_unique<Knight>(WHITE), {6, 0});
    setPiece(std::make_unique<Knight>(BLACK), {6, 7});

     //add the 4 bishops
    setPiece(std::make_unique<Bishop>(WHITE), {2, 0});
    setPiece(std::make_unique<Bishop>(BLACK), {2, 7});
    setPiece(std::make_unique<Bishop>(WHITE), {5, 0});
    setPiece(std::make_unique<Bishop>(BLACK), {5, 7});

     //add the kings and queens
    setPiece(std::make_unique<King>(WHITE), {4, 0});
    setPiece(std::make_unique<King>(BLACK), {4, 7});
    setPiece(std::make_unique<Queen>(WHITE), {3, 0});
    setPiece(std::make_unique<Queen>(BLACK), {3, 7});
    
}

void Board::display() {
    //start from top to bottom so 7 to 0
    for (int y = 7; y >= 0; --y) {
        std::cout << y + 1 << ' ';

        for (int x = 0; x < 8; ++x) {
            const Piece* piece = getPiece({x, y});

            if (!piece) {
                std::cout << ((x + y) % 2 == 0 ? '_' : ' ');
                continue;
            }

            bool white = piece->getColour() == WHITE;
            char symbol = ' ';

            //sets the symbol based on its type and colour 
            switch (piece->getType()) {
                case KING:
                    symbol = white ? 'K' : 'k';
                    break;
                case QUEEN:
                    symbol = white ? 'Q' : 'q';
                    break;
                case ROOK:
                    symbol = white ? 'R' : 'r';
                    break;
                case BISHOP:
                    symbol = white ? 'B' : 'b';
                    break;
                case KNIGHT:
                    symbol = white ? 'N' : 'n';
                    break;
                case PAWN:
                    symbol = white ? 'P' : 'p';
                    break;
            }

            std::cout << symbol;
        }

        //after every row print a new line
        std::cout << '\n';
    }

    std::cout << "\n  abcdefgh\n";
}

Board::Iterator::Iterator(const Board* board, int index) : board{board}, index{index} {}

Piece* Board::Iterator::operator*() const {
    int x = index % 8;
    int y = index / 8; // floor division

    return board->getPiece({x, y});
}

Board::Iterator& Board::Iterator::operator++() {
    ++index;
    return *this;
}

bool Board::Iterator::operator!=(const Iterator& other) const {
    return board != other.board || index != other.index;
}

Board::Iterator Board::begin() const {
    return Iterator{this, 0};
}

Board::Iterator Board::end() const {
    return Iterator{this, 64};
}