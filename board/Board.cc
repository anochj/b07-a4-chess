    #include "Board.h"
    #include <iostream>
    #include "pieces/Pawn.h"
    #include "pieces/Rook.h"
    #include "pieces/Knight.h"
    #include "pieces/Bishop.h"
    #include "pieces/Queen.h"
    #include "pieces/King.h"

    Board::Board() {     
    }
    
    Piece* Board :: getPiece(Coordinate coord) const{
        return board [coord.x][coord.y].get();
    }
    void Board :: setPiece(std::unique_ptr<Piece> piece, Coordinate coord){
        board[coord.x][coord.y] = std::move(piece);
    }
    void Board :: movePiece(const Move &move){
        board[move.end.x][move.end.y] = std::move(board[move.start.x][move.start.y]);
    }

    std::unique_ptr<Piece> Board :: doMove(const Move& move, std::unique_ptr<Piece>& promotedPawn, bool enPassant){
        if (enPassant){
           std::unique_ptr<Piece> captured = std::move(board[move.end.x][move.start.y]);
            movePiece(move);
            return captured; 
        }

        std::unique_ptr<Piece> captured = std::move(board[move.end.x][move.end.y]);
        movePiece(move);

        if (move.promotion.has_value()){
            Colour colour = board [move.end.x][move.end.y]->getColour();
            promotedPawn = std::move(board[move.end.x][move.end.y]);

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
        if (move.end.x == 6){
            movePiece ({{7, move.start.y}, {5, move.start.y}});
        } else if (move.end.x == 2) {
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
        for (int i = 0; i < 8; i++){
            setPiece(std::make_unique<Pawn>(WHITE), {i, 1});
            setPiece(std::make_unique<Pawn>(BLACK), {i, 6});
        }

        setPiece(std::make_unique<Rook>(WHITE), {0, 0});
        setPiece(std::make_unique<Rook>(BLACK), {0, 7});
        setPiece(std::make_unique<Rook>(WHITE), {7, 0});
        setPiece(std::make_unique<Rook>(BLACK), {7, 7});

        setPiece(std::make_unique<Knight>(WHITE), {1, 0});
        setPiece(std::make_unique<Knight>(BLACK), {1, 7});
        setPiece(std::make_unique<Knight>(WHITE), {6, 0});
        setPiece(std::make_unique<Knight>(BLACK), {6, 7});

        setPiece(std::make_unique<Bishop>(WHITE), {2, 0});
        setPiece(std::make_unique<Bishop>(BLACK), {2, 7});
        setPiece(std::make_unique<Bishop>(WHITE), {5, 0});
        setPiece(std::make_unique<Bishop>(BLACK), {5, 7});

        setPiece(std::make_unique<King>(WHITE), {4, 0});
        setPiece(std::make_unique<King>(BLACK), {4, 7});
        setPiece(std::make_unique<Queen>(WHITE), {3, 0});
        setPiece(std::make_unique<Queen>(BLACK), {3, 7});
        
    }

    void Board :: display(){
        for (int i = 7; i > -1; i--){
            for (int j = 0; j < 8; j++){
                Piece* chosen_piece = getPiece({j, i});

                if (chosen_piece == nullptr){
                    std::cout << ". ";
                    continue;
                }

                PieceType piece_type = chosen_piece ->getType();
                Colour piece_colour = chosen_piece->getColour();

                if (piece_colour == WHITE){
                    if (piece_type == KING){
                        std::cout << "K";
                    } else if (piece_type == QUEEN){
                        std::cout << "Q";
                    } else if (piece_type == BISHOP){
                        std::cout << "B";
                    } else if (piece_type == ROOK){
                        std::cout << "R";
                    } else if  (piece_type == KNIGHT){
                        std::cout << "N";
                    } else {
                        std::cout << "P";
                    }
                } else {
                    if (piece_type == KING){
                        std::cout << "k";
                    } else if (piece_type == QUEEN){
                        std::cout << "q";
                    } else if (piece_type == BISHOP){
                        std::cout << "b";
                    } else if (piece_type == ROOK){
                        std::cout << "r";
                    } else if  (piece_type == KNIGHT){
                        std::cout << "n";
                    } else {
                        std::cout << "p";
                    }
                }


            }
            std::cout << std::endl;
        }
    }