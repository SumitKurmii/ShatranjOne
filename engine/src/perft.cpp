#include "perft.h"
#include <algorithm>
#include <stdexcept>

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

std::vector<std::pair<std::string, std::uint64_t>>
perftDivide(Position& pos, int depth) {
    std::vector<std::pair<std::string, std::uint64_t>> results;
    if (depth < 0) {
    throw std::invalid_argument("Depth cannot be negative");
}

if (depth == 0) {
    return results;
}
    std::vector<Move> moves = pos.generateLegalMoves();

    for (const auto& move : moves) {
        UndoState undo;
        pos.makeMove(move, undo);
        std::uint64_t nodes = perft(pos, depth - 1);
        pos.unmakeMove(move, undo);

        // Convert the move to a string representation
        std::string moveStr = moveToString(move);
        results.push_back({moveStr, nodes});
    }
sort(results.begin(), results.end(), [](const auto& a, const auto& b) {
        return a.first < b.first;
    });
    return results;
}