#ifndef SEARCH_H
#define SEARCH_H

#include <optional>
#include "position.h"
#include <cstdint>


constexpr int MATE_SCORE = 100000;

int negamax(Position& pos, int depth, int ply);

struct SearchResult {
   std:: optional< Move > bestMove;
    int score;
    std::uint64_t nodes=0;
};

SearchResult search(Position& pos, int depth);
int alphaBeta(Position& pos, int depth, int ply);
SearchResult searchAlphaBeta(Position& pos, int depth);
#endif // SEARCH_H