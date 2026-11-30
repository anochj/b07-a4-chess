#include "MoveValidator.h"

bool MoveValidator :: isPathClear(const Move& move, const GameState& game, std:: string description) const{
    if (description == "diagnal") {
    int smaller = 0;
    int bigger = 0;
    int x = 0;
    int dir = 0;

    if (move.start.y < move.end.y) {
        smaller = move.start.y;
        bigger = move.end.y;
        x = move.start.x;

        if (move.end.x > move.start.x) {
            dir = 1;
        } else {
            dir = -1;
        }

} else {
    smaller = move.end.y;
    bigger = move.start.y;
    x = move.end.x;

    if (move.start.x > move.end.x) {
        dir = 1;
    } else {
        dir = -1;
    }
}

    for (int i = smaller + 1; i < bigger; i++) {
        x += dir;

        if (game.getBoard().getPiece({x, i}) != nullptr) {
            return false;
        }
    }
        
    } else if (description == "vertical"){
        int smaller = 0;
        int bigger = 0;
        if (move.start.y < move.end.y){
            smaller = move.start.y;
            bigger = move.end.y;
        } else {
            smaller = move.end.y;
            bigger = move.start.y;
        }

        for (int i = smaller + 1; i < bigger; i++){
            if (game.getBoard().getPiece({move.start.x, i}) != nullptr){
                return false;
            }
        }
    } else {
        int smaller = 0;
        int bigger = 0;
        if (move.start.x < move.end.x){
            smaller = move.start.x;
            bigger = move.end.x;
        } else {
            smaller = move.end.x;
            bigger = move.start.x;
        }

        for (int i = smaller + 1; i < bigger; i++){
            if (game.getBoard().getPiece({i, move.start.y}) != nullptr){
                return false;
            }
        }
    }
    return true;
}

bool MoveValidator :: checkKingMovement(const Move& move) const {
    if (move.end.x == move.start.x && move.end.y == move.start.y + 1){
            return true;
        } 
        if (move.end.x == move.start.x && move.end.y == move.start.y - 1){
            return true;
        }
        
        if (move.end.x == move.start.x + 1 && move.end.y == move.start.y){
            return true;
        }

        if (move.end.x == move.start.x - 1 && move.end.y == move.start.y){
            return true;
        }

        if (move.end.x == move.start.x + 1 && move.end.y == move.start.y + 1){
            return true;
        }

        if (move.end.x == move.start.x + 1 && move.end.y == move.start.y - 1){
            return true;
        }

        if (move.end.x == move.start.x - 1 && move.end.y == move.start.y + 1){
            return true;
        }

        if (move.end.x == move.start.x - 1 && move.end.y == move.start.y - 1){
            return true;
        }
        return false;
}

bool MoveValidator :: checkQueenMovement(const Move& move, const GameState& game) const{
    if (move.end.x == move.start.x){
        return (move.end.y != move.start.y) && isPathClear(move, game, "vertical");
    } else if (move.end.y == move.start.y){
        return (move.end.x != move.start.x) && isPathClear(move, game, "horizontal");
    } else if ((move.end.y - move.start.y) == (move.end.x - move.start.x) || (move.end.y - move.start.y) == -(move.end.x - move.start.x)) {
        return (move.end.y != move.start.y) && isPathClear(move, game, "diagnal");
    }
    return false;
}

bool MoveValidator :: checkRookMovement(const Move& move, const GameState& game) const{
    if (move.end.x == move.start.x){
        return (move.end.y != move.start.y) && isPathClear(move, game, "vertical");
    } else if (move.end.y == move.start.y){
        return (move.end.x != move.start.x) && isPathClear(move, game, "horizontal");
    }
    return false;
}
bool MoveValidator :: checkBishopMovement(const Move& move, const GameState& game) const{
    if ((move.end.y - move.start.y) == (move.end.x - move.start.x) || (move.end.y - move.start.y) == -(move.end.x - move.start.x)) {
        return (move.end.x != move.start.x) && isPathClear(move, game, "diagnal");
    }
    return false;
}
bool MoveValidator :: checkKnightMovement(const Move& move) const{
    if ((move.end.y - move.start.y == 2) && (move.end.x - move.start.x == 1)) {
        return true;
    } if ((move.end.y - move.start.y == 2) && (move.end.x - move.start.x == -1)) {
        return true;
    } else if ((move.end.y - move.start.y == 1) && (move.end.x - move.start.x == 2)) {
        return true;
    } else if ((move.end.y - move.start.y == 1) && (move.end.x - move.start.x == -2)) {
        return true;
    } else if ((move.end.y - move.start.y == -1) && (move.end.x - move.start.x == -2)) {
        return true;
    } else if ((move.end.y - move.start.y == -1) && (move.end.x - move.start.x == 2)) {
        return true;
    } else if ((move.end.y - move.start.y == -2) && (move.end.x - move.start.x == -1)) {
        return true;
    }else if ((move.end.y - move.start.y == -2) && (move.end.x - move.start.x == 1)) {
        return true;
    } 
    return false;
}
bool MoveValidator::checkPawnMovement(const Move& move, const GameState& game, Colour currentTurn) const{
     Piece* end_object = game.getBoard().getPiece(move.end);
     if (currentTurn == WHITE && move.end.x == move.start.x && move.end.y == move.start.y + 1 && end_object == nullptr){
        return true;
    }

    if (currentTurn == BLACK && move.end.x == move.start.x && move.end.y == move.start.y - 1 && end_object == nullptr){
        return true;
    }

    if (currentTurn == WHITE && (move.end.x == move.start.x - 1 || move.end.x == move.start.x + 1)  && move.end.y == move.start.y + 1 && end_object != nullptr && end_object->getColour() == BLACK){
        return true;
    }

    if (currentTurn == BLACK && (move.end.x == move.start.x - 1 || move.end.x == move.start.x + 1)  && move.end.y == move.start.y - 1 && end_object != nullptr && end_object->getColour() == WHITE){
        return true;
    }

    if (currentTurn == WHITE && move.start.y == 1 && move.end.x == move.start.x && move.end.y == move.start.y + 2 && game.getBoard().getPiece({move.start.x, move.start.y + 1}) == nullptr && end_object == nullptr){
        return true;
    }

    if (currentTurn == BLACK && move.start.y == 6 && move.end.x == move.start.x && move.end.y == move.start.y - 2 && game.getBoard().getPiece({move.start.x, move.start.y - 1}) == nullptr && end_object == nullptr){
        return true;
    }

    return false;
}

bool MoveValidator::checkPawnAttack(const Move& move, Colour currentTurn) const {

    if (currentTurn == WHITE && move.end.y == move.start.y + 1 && (move.end.x == move.start.x + 1 || move.end.x == move.start.x - 1)) {
        return true;
    }

    if (currentTurn == BLACK && move.end.y == move.start.y - 1 && (move.end.x == move.start.x + 1 || move.end.x == move.start.x - 1)) {
        return true;
    }

    return false;
}

bool  MoveValidator::checkEnPassant(const Move& move, GameState& game, Colour colour) const{
    
    if (!(game.getEnPassantTarget().has_value())){
        return false;
    }

    Coordinate enPassantTarget = game.getEnPassantTarget().value();

    if (game.getBoard().getPiece(enPassantTarget) != nullptr){
        return false;
    }

    if (enPassantTarget.x != move.end.x || enPassantTarget.y != move.end.y){
        return false;
    }

    if (!checkPawnAttack(move, colour)){
        return false;
    }

    Piece *capturingPiece = game.getBoard().getPiece({move.end.x, move.start.y});

    if (capturingPiece == nullptr){
        return false;
    }

    if (capturingPiece ->getColour() == colour){
        return false;
    }

    if (capturingPiece ->getType() != PAWN){
        return false;
    }

    return true;
}


Coordinate MoveValidator :: findKing (const GameState& game, Colour colour) const{
    for (int i = 0; i < 8; i++){
        for (int j =0; j < 8; j++){
            Piece* chosen_piece = game.getBoard().getPiece({i,j});

            if (chosen_piece == nullptr){
                continue;
            }

            if (chosen_piece ->getColour() != colour){
                continue;
            }

            if (chosen_piece ->getType() == KING){
                return {i,j};
            }


        }
    }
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

bool MoveValidator :: isAttacked (const GameState& game, Coordinate kingPiece, Colour otherColour) const{
    for (int i = 0; i < 8; i++){
        for (int j = 0; j < 8; j++){
            Piece* chosen_piece = game.getBoard().getPiece({i,j});

            if (chosen_piece == nullptr){
                continue;
            }

            if (chosen_piece ->getColour() != otherColour){
                continue;
            }

            PieceType type = chosen_piece->getType();
            Move move = {{i, j}, kingPiece};

            if (type == KING){
                if (checkKingMovement(move)){
                    return true;
                }
            } else if (type == QUEEN){
                if (checkQueenMovement(move, game)){
                    return true;
                }
            } else if (type == ROOK){
                if (checkRookMovement(move, game)){
                    return true;
                }
            } else if (type == BISHOP){
                if (checkBishopMovement(move, game)){
                    return true;
                }
            } else if (type == KNIGHT){
                if (checkKnightMovement(move)){
                    return true;
                }
            } else if (type == PAWN){
                if (checkPawnAttack(move, otherColour)){
                    return true;
                }
            }
            
        }
    }
    return false;
}

bool MoveValidator :: isCheckState (const GameState& game, Colour colour) const{
    Coordinate kingPiece = findKing(game, colour);

    if (kingPiece.x == 8 && kingPiece.y == 8) {
        return false;
    }

    if (colour == WHITE){
        return isAttacked (game, kingPiece, BLACK);
    }
    return isAttacked (game, kingPiece, WHITE);
}

bool MoveValidator :: isCheckmate(GameState& game, Colour colour) const{
     
    if (!isCheckState(game, colour)) {
        return false;
    }

    std::vector <Move> allLegalMoves = getAllLegalMoves(game, colour);
    return allLegalMoves.empty();
}

bool MoveValidator :: isStalemate(GameState& game, Colour colour) const{
     
    if (isCheckState(game, colour)) {
        return false;
    }

    std::vector <Move> allLegalMoves = getAllLegalMoves(game, colour);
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

    if (move.promotion.has_value()){
        if (start_type != PAWN){
            return false;
        }

        if (move.promotion.value() != QUEEN && move.promotion.value() != ROOK && move.promotion.value() != KNIGHT && move.promotion.value() != BISHOP){
            return false;
        }

        if (currentTurn == WHITE && move.end.y != 7 || currentTurn == BLACK && move.end.y != 0){
            return false;
        }
    } else {
        if (start_type == PAWN && currentTurn == WHITE && move.end.y == 7 || start_type == PAWN && currentTurn == BLACK && move.end.y == 0){
            return false;
        }
    }

    bool enPassant = false;

    if (start_type == KING){
        if (move.start.x == 4 && (move.end.x == 2 || move.end.x == 6) && move.start.y == move.end.y){
            if (!canCastle(move, game)){
                return false;
            }
        } else {
            if (!checkKingMovement(move)){
            return false;
            }
        }

    } else if (start_type == QUEEN){
        if (!checkQueenMovement(move, game)){
            return false;
        }
    } else if (start_type == ROOK){
        if (!checkRookMovement(move, game)){
            return false;
        }
    } else if (start_type == BISHOP){
        if (!checkBishopMovement(move, game)){
            return false;
        }
    } else if (start_type == KNIGHT){
        if (!checkKnightMovement(move)){
            return false;
        }
    } else if (start_type == PAWN){
        if (!checkPawnMovement(move, game, currentTurn)) {
            if (!checkEnPassant(move, game, currentTurn)){
                return false;
            } else {
                enPassant = true;
            }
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

    for (int i = 0; i < 8; i++){
        for (int j = 0; j < 8; j++){
            for (int k = 0; k < 8; k++){
                for (int m = 0; m < 8; m++){
                    Piece* start_object = game.getBoard().getPiece({i, j});
                    if (start_object == nullptr || start_object->getColour() != colour){
                        continue;
                    }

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