#include "move.h"
#include "position.h"


//** Convert a square index to its string representation (e.g., 0 -> "a1") */
std::string squareToString(int square) {
    if(square<0||square>=64){
        return "";
    }
    char file= 'a'+square%8;
    char rank= '1'+square/8;
    return std::string(1, file) + std::string(1, rank);
}

std::string moveToString(const Move& move) {
    std::string moveStr = squareToString(move.from) + squareToString(move.to);
    if(move.type==PROMOTION){
        char promoChar;
        switch (move.promotion) {
            case WQ:
            case BQ:
                promoChar='q';
                break;
            case WR:
            case BR:
                promoChar='r';
                break;
            case WB:
            case BB:
                promoChar='b';
                break;
            case WN:
            case BN:
                promoChar='n';
                break;
            default:
                promoChar='?';
        }
        moveStr+=promoChar;
    }
    return moveStr;
}
