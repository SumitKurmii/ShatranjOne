#include <iostream>
#include <chrono>
#include <vector>
#include <algorithm>
#include <string>
#include "../src/search.h"

using SearchFunction = SearchResult (*)(Position&, int);

void benchmarkSearch(
    Position& pos,
    int depth,
    SearchFunction algorithm,
    const std::string& name
) {
    constexpr int repetitions = 7;

    std::vector<double> times;
    SearchResult result{};

    for (int i = 0; i < repetitions; i++) {
        auto start = std::chrono::steady_clock::now();

        result = algorithm(pos, depth);

        auto end = std::chrono::steady_clock::now();

        double elapsed =
            std::chrono::duration<double, std::milli>(end - start).count();

        times.push_back(elapsed);
    }

    std::sort(times.begin(), times.end());

    double medianTime = times[times.size() / 2];

    std::cout << name
              << " | Depth: " << depth
              << " | Score: " << result.score
              << " | Nodes: " << result.nodes
              << " | Median Time: " << medianTime << " ms\n";
}

int main() {
    Position pos;

    if (!pos.loadFEN(
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1")) {
        std::cerr << "Failed to load starting position\n";
        return 1;
    }

    for (int depth = 1; depth <= 4; depth++) {
        benchmarkSearch(pos, depth, search, "Negamax");

        benchmarkSearch(pos, depth, searchAlphaBeta, "Alpha-Beta");

        std::cout << '\n';
    }

    return 0;
}