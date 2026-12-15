#include "evaluation.h"
#include <cstdlib>


// Evaluates the position and returns a score from the perspective of the side to move.
//it is only a material evaluation, so it is not very sophisticated. It returns a positive score if the side to move is winning, and a negative score if the side to move is losing.
int evaluate(const Position& pos) {
    constexpr int pieceValues[7] ={0,100,0,900,330,320,500};
     int score=0;
     Color sideToMove=pos.getSideToMove();
     for(int sq=0;sq<64;sq++){
        int pieceCode=pos.getPieceCode(sq);
        if(pieceCode==0)continue;
        int idx=std::abs(pieceCode);
        int value=pieceValues[idx];
        if(pieceCode>0)score += value;
        else score -= value;
     }
     return (sideToMove == WHITE) ? score : -score;
}
