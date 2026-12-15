#ifndef SEARCH_H
#define SEARCH_H

#include <optional>
#include "position.h"

constexpr int MATE_SCORE = 100000;

int negamax(Position& pos, int depth, int ply);

struct SearchResult {
   std:: optional< Move > bestMove;
    int score;
};

SearchResult search(Position& pos, int depth);
#endif // SEARCH_H