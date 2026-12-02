#include "MoveValidator.h"
#include "core/GameState.h"
#include "pieces/Piece.h"

//checks if there aren't any pieces in the path between the start and the end
bool MoveValidator :: isPathClear(const Move& move, const GameState& game) const{
    //variables to check which way its moving
    int hor_dir = 0;
    int vert_dir = 0;


    //its moving upwards
    if (move.start.y < move.end.y) {
        vert_dir = 1;
    //its moving downwards
    } else if (move.start.y > move.end.y){
        vert_dir = -1;   
    }

    //its moving right
    if (move.start.x < move.end.x) {
        hor_dir = 1;
    //its moving left
    } else if (move.start.x > move.end.x){
        hor_dir = -1;   
    }

    int x = move.start.x;
    int y = move.start.y;

    //loops through the path and checks if there is an object in it
    while (x != move.end.x || y != move.end.y){
        x += hor_dir;
        y += vert_dir;

        //we dont need to check our final destination
        if (x == move.end.x && y == move.end.y) {
            break;
        }

        //if there is an object in the path that immediately return false
        if (game.getBoard().getPiece({x, y}) != nullptr) {
            return false;
        }
    }

    return true;
}

bool MoveValidator::checkPawnAttack(const Move& move, Colour currentTurn) const {

    //white pawn is capturing an existing black piece by moving up left or up right 
    if (currentTurn == WHITE && move.end.y == move.start.y + 1 && (move.end.x == move.start.x + 1 || move.end.x == move.start.x - 1)) {
        return true;
    }

    //black pawn is capturing an existing white piece by moving up left or up right (down by coordinates)
    if (currentTurn == BLACK && move.end.y == move.start.y - 1 && (move.end.x == move.start.x + 1 || move.end.x == move.start.x - 1)) {
        return true;
    }

    return false;
}

bool  MoveValidator::checkEnPassant(const Move& move, GameState& game, Colour colour) const{
    //the last move wasn't a double push so enpassant isnt possible
    if (!(game.getEnPassantTarget().has_value())){
        return false;
    }

    Coordinate enPassantTarget = game.getEnPassantTarget().value();
    //if there is a piece at the place we're trying to enpassant to then it can't happen
    if (game.getBoard().getPiece(enPassantTarget) != nullptr){
        return false;
    }
    //if the move.end isn't the target for enPassant then it cant be down
    if (enPassantTarget.x != move.end.x || enPassantTarget.y != move.end.y){
        return false;
    }

    //checks if its a valid pawn attack, because the pawn needs to move up and left/right
    if (!checkPawnAttack(move, colour)){
        return false;
    }

    //there needs to be a piece at the left/right of the starting piece at the start
    Piece *capturingPiece = game.getBoard().getPiece({move.end.x, move.start.y});

    //return false if that dont exist
    if (capturingPiece == nullptr){
        return false;
    }
    //if the piece is the same colour then its not an opposing piece and cant be captured so reject
    if (capturingPiece ->getColour() == colour){
        return false;
    }
    //if the piece isnt a pawn then it didnt get double pushed and cant be captured via enpassant
    if (capturingPiece ->getType() != PAWN){
        return false;
    }

    return true;
}


//finds the king square
Coordinate MoveValidator :: findKing (const GameState& game, Colour colour) const{
    //loops through the entire board
    for (int i = 0; i < 8; i++){
        for (int j =0; j < 8; j++){

            //get the piece pointer at that coordinate
            Piece* chosen_piece = game.getBoard().getPiece({i,j});

            //if it doesnt exist, there aren't any pieices there so continue
            if (chosen_piece == nullptr){
                continue;
            }

            //if there is a piece of another colour it cant be the king we're looking for so skip
            if (chosen_piece ->getColour() != colour){
                continue;
            }

            //if it is the same colour and a king that return that coordinate
            if (chosen_piece ->getType() == KING){
                return {i,j};
            }
        }
    }
    //default coordinate if kind cant be found
    return {8,8};
}

int MoveValidator :: numberOfKings(const GameState& game, Colour colour) const {
    int count = 0;

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++) {
            Piece* chosen_piece = game.getBoard().getPiece({i,j});

            if (chosen_piece == nullptr){
                continue;
            }

            if (chosen_piece ->getColour() != colour){
                continue;
            }

            if (chosen_piece ->getType() == KING){
                count++;
            }
        }
    }

    return count;
}

//checks if a piece is being attacked
bool MoveValidator :: isAttacked (const GameState& game, Coordinate kingPiece, Colour otherColour) const{
    //gets every piece on the board via 2 for loops
    for (int i = 0; i < 8; i++){
        for (int j = 0; j < 8; j++){
            Piece* chosen_piece = game.getBoard().getPiece({i,j});

            //if there isnt a piece at the slot then our given piece cant be attacked by it
            if (chosen_piece == nullptr){
                continue;
            }
            //if the piece is the same colour as our given piece, our given piece cant be attacked by it
            if (chosen_piece ->getColour() != otherColour){
                continue;
            }
            //checks the type of the piece at the slot to see if it can capture the king via a valid move (see if the king is in check)
            PieceType type = chosen_piece->getType();
            Move move = {{i, j}, kingPiece};

            if (type == PAWN) {
                //checks if its a valid pawn attack
                if (checkPawnAttack(move, otherColour)) {
                    return true;
                }
            } else {
                //checks if its a valid move for any other piece via the isValidMovement within the pieces class
                if (!chosen_piece->isValidMovement(move, game)) {
                    continue;
                }

                //if the type is bishop, rook, or queen check if the path is clear, skips through if it isnt
                if (type == BISHOP){
                    if (!isPathClear(move, game)){
                        continue;
                    }

                } else if (type == ROOK){
                    if (!isPathClear(move, game)){
                        continue;
                    }

                } else if (type == QUEEN){
                    if (!isPathClear(move, game)){
                        continue;
                    }    
                }

                return true;
            }
            
        }
    }
    return false;
}

//checks if the given king is in check
bool MoveValidator :: isCheckState (const GameState& game, Colour colour) const{
    Coordinate kingPiece = findKing(game, colour);
     //rare case: king cant be found
    if (kingPiece.x == 8 && kingPiece.y == 8) {
        return false;
    }

    //checks if the given king is under attack via the isAttacked() function
    if (colour == WHITE){
        return isAttacked (game, kingPiece, BLACK);
    }
    return isAttacked (game, kingPiece, WHITE);
}

//checks checkmate by seeing if the king is currently under check and has no legal moves
bool MoveValidator :: isCheckmate(GameState& game, Colour colour) const{
     
    //king is in check
    if (!isCheckState(game, colour)) {
        return false;
    }

    std::vector <Move> allLegalMoves = getAllLegalMoves(game, colour);
    //if there are no legal moves, then checkmate or else game continues
    return allLegalMoves.empty();
}

bool MoveValidator :: isStalemate(GameState& game, Colour colour) const{
     
    //king is not in check
    if (isCheckState(game, colour)) {
        return false;
    }

    std::vector <Move> allLegalMoves = getAllLegalMoves(game, colour);
    //if there are no legal moves, then stalemate or else game continues
    return allLegalMoves.empty();
}

bool MoveValidator :: kingCanCastle(const Move& move, GameState& game) const{
    if (move.start.x != 4){
        return false;
    }

    if (move.end.x != 2 && move.end.x != 6){
        return false;
    }

    int row = move.start.y;

    if (row != move.end.y || (row != 0 && row != 7)){
    return false;
    }

    Piece* start_object = game.getBoard().getPiece(move.start);
    if (start_object == nullptr){
        return false;
    }
    
    if (start_object ->getType() != KING){
        return false;
    }

    Colour colour = start_object ->getColour();

    if (colour == WHITE && row != 0){
        return false;
    }

    if (colour == BLACK && row != 7){
        return false;
    }

    if (colour == WHITE && move.end.x == 6 && !(game.getCanWhiteKingSideCastle())){
        return false;
    }

    if (colour == WHITE && move.end.x == 2 && !(game.getCanWhiteQueenSideCastle())){
        return false;
    }

    if (colour == BLACK && move.end.x == 6 && !(game.getCanBlackKingSideCastle())){
        return false;
    }

    if (colour == BLACK && move.end.x == 2 && !(game.getCanBlackQueenSideCastle())){
        return false;
    }


    if (isCheckState(game, colour)){
        return false;
    }

    bool inCheck = false;
    int i = 4;
    int dir = 0;
    
    if (move.end.x == 2){
        dir = -1;
    } else {
        dir = 1;
    }

    while (!inCheck){
        i += dir;

        Coordinate destination = {i, row};
        Move temporaryMove = {move.start, destination};
        std::unique_ptr<Piece> promotedPawn = nullptr;
        std::unique_ptr<Piece> captured = game.getBoard().doMove(temporaryMove, promotedPawn, false);
        inCheck = isCheckState(game, colour);
        game.getBoard().undoMove(temporaryMove, std::move(captured), promotedPawn, false);

        if (i == move.end.x){
            break;
        }
    }

    if (inCheck){
        return false;
    }

    return true;
}

bool MoveValidator :: rookCanCastle(const Move& move, GameState& game) const{
    int row = move.start.y;
    int rookNeedsToBe = 0;

    if (move.end.x == 6){
        rookNeedsToBe = 7;
    } else {
        rookNeedsToBe = 0;
    }

    Piece* start_object = game.getBoard().getPiece({rookNeedsToBe, row}); 
    
    if (start_object == nullptr){
        return false;
    }

    if (start_object -> getType() != ROOK){
        return false;
    }

    Colour colour = start_object -> getColour();  

    if (row == 0 && colour != WHITE){
        return false;
    }

    if (row == 7 && colour != BLACK){
        return false;
    }
  
    return true;
}

bool MoveValidator :: canCastle(const Move& move, GameState& game) const{
    int i = 4;
    int dir = 0;

    if (move.end.x == 6){
        dir = 1;
    } else {
        dir = -1;
    }

    while (i != move.end.x){
        i += dir;
        if (game.getBoard().getPiece({i, move.start.y}) != nullptr){
            return false;
        }
    }

    if (move.end.x == 2 && game.getBoard().getPiece({1, move.start.y}) != nullptr){
        return false;
    }

    if (!kingCanCastle(move, game) || !rookCanCastle(move, game)){
        return false;
    }

    return true;


}

bool MoveValidator :: isLegalMove(GameState& game, const Move& move, const Colour& currentTurn) const{
    // TODO: make a helper method to validate x, y
    if (move.start.x >= 8 || move.start.x < 0 || move.start.y < 0 || move.start.y >= 8){
            return false;
        }

    if (move.end.x >= 8 || move.end.y >= 8 || move.end.x < 0 || move.end.y < 0){
            return false;
        }

    Piece* start_object = game.getBoard().getPiece(move.start);
    Piece* end_object = game.getBoard().getPiece(move.end);

    if (start_object == nullptr){
        return false;
    }

    if (start_object ->getColour() != currentTurn){
        return false;
    }

    PieceType start_type = start_object ->getType();

    if (end_object != nullptr && start_object->getColour() == end_object->getColour()){
        return false;
    }

    // promotion logic
    if (move.promotion.has_value()){
        if (start_type != PAWN){
            return false;
        }

        // TODO: maybe just check if it's a king or a pawn, and reject if it is
        if (move.promotion.value() != QUEEN && move.promotion.value() != ROOK && move.promotion.value() != KNIGHT && move.promotion.value() != BISHOP){
            return false;
        }

        if (
            (currentTurn == WHITE && move.end.y != 7) || 
            (currentTurn == BLACK && move.end.y != 0)
        ){
            return false;
        }
    } else {
        // checking if a promotion is required
        if (start_type == PAWN && currentTurn == WHITE && move.end.y == 7 || start_type == PAWN && currentTurn == BLACK && move.end.y == 0){
            return false;
        }
    }

    bool enPassant = false;

    // pawn movement
    if (start_type == PAWN){
        if (!start_object->isValidMovement(move, game)) {
            if (!checkEnPassant(move, game, currentTurn)){
                return false;
            } else {
                enPassant = true;
            }
        }
    } 
    // king movement
    else if (start_type == KING) {
        bool isCastling =
            move.start.x == 4 &&
            move.start.y == move.end.y &&
            (move.end.x == 2 || move.end.x == 6);

        if (isCastling) {
            if (!canCastle(move, game)) {
                return false;
            }
        } else if (!start_object->isValidMovement(move, game)) {
            return false;
        }
    }
    else if (!start_object ->isValidMovement(move, game)){
        return false;
    }

    //if the type is bishop, rook, or queen check if the path is clear, skips through if it isnt
                if (start_type == BISHOP){
                    if (!isPathClear(move, game)){
                        return false;
                    }

                } else if (start_type == ROOK){
                    if (!isPathClear(move, game)){
                        return false;
                    }

                } else if (start_type == QUEEN){
                    if (!isPathClear(move, game)){
                        return false;
                    }    
                }


    std::unique_ptr<Piece> promotedPawn = nullptr;
    std::unique_ptr<Piece> captured = game.getBoard().doMove(move, promotedPawn, enPassant);
    bool inCheck = isCheckState(game, currentTurn);
    game.getBoard().undoMove(move, std::move(captured), promotedPawn, enPassant);
    return !(inCheck);
}

std::vector <Move> MoveValidator :: getAllLegalMoves(GameState &game, Colour colour) const{
    std::vector<Move> allLegalMoves;

    //Uses 4 for loops to simulate all the possible starting and endings states
    for (int i = 0; i < 8; i++){
        for (int j = 0; j < 8; j++){
            for (int k = 0; k < 8; k++){
                for (int m = 0; m < 8; m++){
                    //the start object is in {i,j} and it is moving to {k,m}
                    Piece* start_object = game.getBoard().getPiece({i, j});

                    //If there is nothing at {i,j} or the piece of {i,j} belongs to the other person, we skip it
                    if (start_object == nullptr || start_object->getColour() != colour){
                        continue;
                    }

                    //If it is a pawn that can be promoted, add all possible promotions that dont lead to check and are legal
                    if (start_object->getType() == PAWN && (start_object->getColour() == WHITE && m == 7 || start_object->getColour() == BLACK && m == 0)){
                        
                        Move promoteQueen = {{i, j}, {k, m}, QUEEN};
                        if (isLegalMove(game, promoteQueen, colour)){
                            allLegalMoves.push_back(promoteQueen);
                        }

                        Move promoteRook = {{i, j}, {k, m}, ROOK};
                        if (isLegalMove(game, promoteRook, colour)){
                            allLegalMoves.push_back(promoteRook);
                        }

                        Move promoteBishop = {{i, j}, {k, m}, BISHOP};
                        if (isLegalMove(game, promoteBishop, colour)){
                            allLegalMoves.push_back(promoteBishop);
                        }

                        Move promoteKnight = {{i, j}, {k, m}, KNIGHT};
                        if (isLegalMove(game, promoteKnight, colour)){
                            allLegalMoves.push_back(promoteKnight);
                        }



                    } else {
                        //otherwise just add the move of the piece from {i,j} to {k,m} if its legal
                        Move move = {{i, j}, {k, m}};
                        if (isLegalMove(game, move, colour)){
                            allLegalMoves.push_back(move);
                        }
                    }
                }
            }
        }
    }
    return allLegalMoves;
}

bool MoveValidator :: arePawnsOnEdgeRows(GameState &game) const {
    for (int i = 0; i < 8; i++) {
        Piece* top_piece = game.getBoard().getPiece({i,0});
        Piece* bottom_piece = game.getBoard().getPiece({i,7});

        if (top_piece != nullptr && top_piece ->getType() == PAWN){
            return true;
        }
        if (bottom_piece != nullptr && bottom_piece ->getType() == PAWN){
            return true;
        }
    }

    return false;
};