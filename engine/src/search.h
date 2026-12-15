#ifndef SEARCH_H
#define SEARCH_H

#include "position.h"

constexpr int MATE_SCORE = 100000;

int negamax(Position& pos, int depth, int ply);

#endif // SEARCH_H