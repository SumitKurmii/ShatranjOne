# ShatranjOne

[![C++ Engine CI](https://github.com/SumitKurmii/ShatranjOne/actions/workflows/ci.yml/badge.svg)](https://github.com/SumitKurmii/ShatranjOne/actions/workflows/ci.yml)

ShatranjOne is a chess engine I built from scratch in C++17. It generates legal moves, evaluates positions, and picks a move using fixed-depth negamax with alpha-beta pruning. The engine works today; UCI support and a playable web app are planned.

## What works

- **Board and rules:** FEN parsing and serialization, legal move generation (including castling, en passant, and promotion), reversible moves, checkmate, and stalemate.
- **Correctness:** Perft checks against six reference positions. The [verified CI run](https://github.com/SumitKurmii/ShatranjOne/actions/runs/49888965616) passed 335 tests in Debug, Release, and AddressSanitizer/UndefinedBehaviorSanitizer builds.
- **Search:** Material evaluation, plain negamax as a baseline, and fail-soft alpha-beta with mate-distance scoring.

## Benchmark: alpha-beta vs. plain negamax

On the starting position at depth 4, both algorithms returned the same score:

| Metric | Plain negamax | Alpha-beta |
| --- | ---: | ---: |
| Search nodes | 206,604 | 1,417 |

That is **99.31% fewer nodes** and a **141.75× median runtime speedup** in this benchmark. These figures are for one position and depth; they do not measure playing strength. See the [benchmark setup and full results](docs/benchmarks.md).

## Quick start

Requires a C++17 compiler, CMake 3.20+, and internet access during the first configuration to fetch GoogleTest. Run the commands from the repository root after cloning.

```sh
git clone https://github.com/SumitKurmii/ShatranjOne.git
cd ShatranjOne
cmake -S engine -B engine/build -DCMAKE_BUILD_TYPE=Debug
cmake --build engine/build -j 4
ctest --test-dir engine/build --output-on-failure
./engine/build/shatranj-one divide 3
```

On Windows with MinGW, configure with `cmake -S engine -B engine/build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Debug` and run `.\engine\build\shatranj-one.exe divide 3`. The build and test commands are the same.

`divide 3` prints the number of legal continuations under each starting move and ends with `Total nodes: 8902`. The CLI currently exposes perft divide; search is available through the [C++ interface](engine/src/search.h) and the benchmark executable.

To build the benchmark in Release:

```sh
cmake -S engine -B engine/build-release -DCMAKE_BUILD_TYPE=Release
cmake --build engine/build-release --target search_benchmark -j 4
./engine/build-release/search_benchmark
```

On Windows with MinGW, add `-G "MinGW Makefiles"` to the configure command and run `.\engine\build-release\search_benchmark.exe`.

## Code and docs

- [Position and legal move generation](engine/src/position.cpp)
- [Evaluation](engine/src/evaluation.cpp), [search](engine/src/search.cpp), and [search tests](engine/tests/search_test.cpp)
- [Move-generation correctness report](docs/MOVE_GENERATION_GATE.md) and [benchmark report](docs/benchmarks.md)
- [Project vision](PROJECT_VISION.md)

## Next milestones

Quiescence search → iterative deepening and search limits → move ordering and transposition tables → UCI → playable web app. The current evaluation is material-only, and playing strength has not been formally measured.

Built by [Sumit Kurmi](https://github.com/SumitKurmii), B.Tech ECE, NIT Jamshedpur.
