#include"search.h"
#include"evaluation.h"
#include <algorithm>
#include <vector>

/*
**Negamax is a recursive search algorithm that explores the game tree to
 find the best move for the current player.
 It assumes that both players play optimally and tries to maximize the score
 for the current player while minimizing the score for the opponent.
  The algorithm uses a depth-first search approach, exploring moves to a specified depth

Static evaluation is used when the search reaches
depth zero in a nonterminal position.

Positions with no legal moves return a checkmate
score or zero for stalemate.
*/

static int negamaxImpl(Position& pos,int depth , int ply,std::uint64_t& nodes){
    nodes++;
std::vector<Move> moves=pos.generateLegalMoves();
    if(moves.empty()){
        if(pos.isInCheck(pos.getSideToMove())){
            return -MATE_SCORE+ply;
        }else{
            return 0;
        }
    }
     if(depth==0){
        return evaluate(pos);
     }
     int bestScore=-MATE_SCORE;
     for(const Move& move:moves){
        UndoState undo;
        pos.makeMove(move,undo);
        int score=-negamaxImpl(pos,depth-1,ply+1,nodes);
        pos.unmakeMove(move,undo);
        bestScore=std::max(bestScore,score);
     }
     return bestScore;
}


//it works as a wraper
int negamax(Position& pos, int depth, int ply){
    std:: uint64_t nodes=0;
   return negamaxImpl(pos,depth,ply,nodes);
}



SearchResult search(Position& pos, int depth) {
std::vector<Move>moves=pos.generateLegalMoves();
 SearchResult result{};
result.nodes=1;
if(moves.empty()){

    if(pos.isInCheck(pos.getSideToMove())){
        result.score=-MATE_SCORE;

    }
    else result.score=0;
    return result;
}
if(depth==0){

    result.score=evaluate(pos);
    return result;
}
int bestScore=-MATE_SCORE;
std::optional<Move> bestMove;
for(const Move& move:moves){
    UndoState undo;
    pos.makeMove(move,undo);
    int score=-negamaxImpl(pos,depth-1,1,result.nodes);
    pos.unmakeMove(move,undo);
    if(score>bestScore){
        bestScore=score;
        bestMove=move;
    }
}
result.score=bestScore;
result.bestMove=bestMove;
return result;
}
static int alphaBetaImpl(
                 Position& pos,
                int depth,
                int ply,
                int alpha,
                int beta,
                std::uint64_t& nodes
              )
    {
      nodes++;
     std::vector<Move> moves=pos.generateLegalMoves();
    if(moves.empty()){
        if(pos.isInCheck(pos.getSideToMove())){
            return -MATE_SCORE+ply;
        }else{
            return 0;
        }
    }
     if(depth==0){
        return evaluate(pos);
     }
     int bestScore=-MATE_SCORE;

     for(const Move& move:moves){
        UndoState undo;
        pos.makeMove(move,undo);
        int score=-alphaBetaImpl(pos,depth-1,ply+1,-beta,-alpha,nodes);
        pos.unmakeMove(move,undo);
        alpha=std::max(alpha,score);

        bestScore=std::max(bestScore,score);
        if(alpha>=beta)break;
     }
     return bestScore;
}

int alphaBeta(Position& pos, int depth, int ply){
     std:: uint64_t nodes=0;

     return alphaBetaImpl(pos,depth,ply,-MATE_SCORE,MATE_SCORE,nodes);
}

SearchResult searchAlphaBeta(Position& pos, int depth){
    std::vector<Move>moves=pos.generateLegalMoves();
    SearchResult result{};
    result.nodes=1;

if(moves.empty()){

    if(pos.isInCheck(pos.getSideToMove())){
        result.score=-MATE_SCORE;

    }
    else result.score=0;
    return result;
}
if(depth==0){

    result.score=evaluate(pos);
    return result;
}
int bestScore=-MATE_SCORE;
int alpha=-MATE_SCORE;
int beta=MATE_SCORE;
std::optional<Move> bestMove;
for(const Move& move:moves){
    UndoState undo;
    pos.makeMove(move,undo);
    int score=-alphaBetaImpl(pos,depth-1,1,-beta,-alpha,result.nodes);
    pos.unmakeMove(move,undo);
    alpha=std::max(score,alpha);
    if(score>bestScore){
        bestScore=score;
        bestMove=move;
    }

}
result.score=bestScore;
result.bestMove=bestMove;
return result;


}