#ifndef PERFT_H
#define PERFT_H

#include<cstdint>
#include "position.h"
#include <vector>
#include <utility>
#include <string>
std::uint64_t perft(Position& pos, int depth);
std::vector<std::pair<std::string, std::uint64_t>>
perftDivide(Position& pos, int depth);
#endif