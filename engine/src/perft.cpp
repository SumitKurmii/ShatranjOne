#include "perft.h"

std::uint64_t perft(Position& pos, int depth) {
    if( depth ==0){
        return 1;
    }
    std::uint64_t nodes =0;
    std::vector<Move> moves = pos.generateLegalMoves();
    for(const auto& move : moves){
        UndoState undo;
        pos.makeMove(move, undo);
        nodes += perft(pos, depth - 1);
        pos.unmakeMove(move, undo);
    }

    return nodes;
}