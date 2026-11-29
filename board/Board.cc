    #include "Board.h"
    #include <iostream>

    Board::Board() {     
    }
    
    Piece* Board :: getPiece(Coordinate coord) const{
        return board [coord.x][coord.y].get();
    }
    void Board :: setPiece(std::unique_ptr<Piece> piece, Coordinate coord){
        board[coord.x][coord.y] = std::move(piece);
    }
    void Board :: movePiece(Move &move){
        board[move.end.x][move.end.y] = std::move(board[move.start.x][move.start.y]);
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
            setPiece(std::make_unique<Piece>(WHITE, PAWN), {i, 1});
            setPiece(std::make_unique<Piece>(BLACK, PAWN), {i, 6});
        }

        setPiece(std::make_unique<Piece>(WHITE, ROOK), {0, 0});
        setPiece(std::make_unique<Piece>(BLACK, ROOK), {0, 7});
        setPiece(std::make_unique<Piece>(WHITE, ROOK), {7, 0});
        setPiece(std::make_unique<Piece>(BLACK, ROOK), {7, 7});

        setPiece(std::make_unique<Piece>(WHITE, KNIGHT), {1, 0});
        setPiece(std::make_unique<Piece>(BLACK, KNIGHT), {1, 7});
        setPiece(std::make_unique<Piece>(WHITE, KNIGHT), {6, 0});
        setPiece(std::make_unique<Piece>(BLACK, KNIGHT), {6, 7});

        setPiece(std::make_unique<Piece>(WHITE, BISHOP), {2, 0});
        setPiece(std::make_unique<Piece>(BLACK, BISHOP), {2, 7});
        setPiece(std::make_unique<Piece>(WHITE, BISHOP), {5, 0});
        setPiece(std::make_unique<Piece>(BLACK, BISHOP), {5, 7});

        setPiece(std::make_unique<Piece>(WHITE, KING), {4, 0});
        setPiece(std::make_unique<Piece>(BLACK, KING), {4, 7});
        setPiece(std::make_unique<Piece>(WHITE, QUEEN), {3, 0});
        setPiece(std::make_unique<Piece>(BLACK, QUEEN), {3, 7});
        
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