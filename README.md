# ShatranjOne

[![C++ Engine CI](https://github.com/SumitKurmii/ShatranjOne/actions/workflows/ci.yml/badge.svg)](https://github.com/SumitKurmii/ShatranjOne/actions/workflows/ci.yml)

ShatranjOne is a chess engine I built from scratch in C++17. It generates legal moves, evaluates positions, and picks a move using fixed-depth negamax with alpha-beta pruning. The engine works today; UCI support and a playable web app are planned.

## What works

- **Board and rules:** FEN parsing and serialization, legal move generation (including castling, en passant, and promotion), reversible moves, checkmate, and stalemate.
- **Correctness:** Perft checks against six reference positions. The [verified CI run](https://github.com/SumitKurmii/ShatranjOne/actions/runs/49888965616) passed 335 tests in Debug, Release, and AddressSanitizer/UndefinedBehaviorSanitizer builds.
- **Search:** Material evaluation, plain negamax as a baseline, and fail-soft alpha-beta with mate-distance scoring.

## Engine architecture

| Module | Responsibility |
| --- | --- |
| [Position](engine/src/position.cpp) | 64-square board, FEN, attack detection, legal move generation, and make/unmake |
| [Move](engine/src/move.h) | Move representation and coordinate notation |
| [Evaluation](engine/src/evaluation.cpp) | Material score from the side-to-move's perspective |
| [Search](engine/src/search.cpp) | Negamax, fail-soft alpha-beta, best-move selection, and node counting |
| [Perft](engine/src/perft.cpp) | Counts legal move sequences and reports totals by root move |

Moves are applied and undone on the same position. An `UndoState` holds the information needed to restore it. This lets the recursive search explore a branch without leaving changes behind for the next one.

## How search works

1. Generate legal moves. With no legal moves, return a mate score if the side to move is in check, or zero for stalemate.
2. At depth zero, return the material score. Otherwise, try each legal move, recurse, negate the opponent's score, and undo the move.
3. Alpha-beta carries a score window down the tree. When a move reaches or exceeds beta, the remaining siblings cannot change the decision at that node.
4. The root reports the best move, score, and visited node count. Mate scores include the distance from the root, so the engine prefers faster wins and slower losses.

Plain negamax stays in the code as a reference for checking alpha-beta's scores. The current search has no quiescence, so a recapture just beyond the depth limit can still be missed.

## Benchmark: alpha-beta vs. plain negamax

Both searches used the standard starting position, the same material evaluation, and the same search depths. Timings are medians of seven runs per algorithm and depth, measured in a Windows 11 Release build with GCC.

| Depth (plies) | Negamax nodes | Alpha-beta nodes | Negamax (ms) | Alpha-beta (ms) |
| ---: | ---: | ---: | ---: | ---: |
| 1 | 21 | 21 | 0.0581 | 0.0605 |
| 2 | 421 | 60 | 0.7056 | 0.2155 |
| 3 | 9,323 | 586 | 21.7380 | 0.9257 |
| 4 | 206,604 | 1,417 | 293.9970 | 2.0741 |

The scores agreed at every measured depth. At depth 4, alpha-beta visited **99.31% fewer nodes** and ran **141.75× faster** by median runtime. At depth 1 it was slightly slower. The starting position produces many equal scores under material-only evaluation, so this benchmark measures pruning on one position, not general speedup or playing strength.

See the [full benchmark report](docs/benchmarks.md) and [benchmark source](engine/benchmarks/search_benchmark.cpp).

## Reference Perft Results

Perft is used to validate legal move generation and reversible move execution.

| Position | Depth 1 | Depth 2 | Depth 3 | Depth 4 |
|---|---:|---:|---:|---:|
| Starting position | 20 | 400 | 8,902 | 197,281 |
| Kiwipete | 48 | 2,039 | 97,862 | 4,085,603 |
| Position 3 | 14 | 191 | 2,812 | 43,238 |
| Position 4 | 6 | 264 | 9,467 | 422,333 |
| Position 5 | 44 | 1,486 | 62,379 | 2,103,487 |
| Position 6 | 46 | 2,079 | 89,890 | 3,894,594 |

Perft counts only legal sequences reaching the requested depth. Search node counts also include internal positions and the root. That is why the starting position has 8,902 perft nodes but 9,323 plain negamax nodes at depth 3.

## Tests and CI

| Coverage | Tests |
| --- | ---: |
| Engine setup, position, and FEN | 90 |
| Attack and check detection | 30 |
| Make/unmake | 32 |
| Pseudo-legal generation and legal filtering | 50 |
| Coordinate notation | 12 |
| Perft and divide | 44 |
| Checkmate and stalemate | 8 |
| Validated move application | 12 |
| Material evaluation | 12 |
| Negamax, root search, and alpha-beta | 45 |
| **Total** | **335** |

The search tests cover score agreement, legal best moves, mate distance, node counts, and position restoration. The [recorded CI run](https://github.com/SumitKurmii/ShatranjOne/actions/runs/49888965616) passed in Debug, Release, and ASan/UBSan configurations. See the [search tests](engine/tests/search_test.cpp) and the [move-generation correctness report](docs/MOVE_GENERATION_GATE.md).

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

`divide 3` prints the number of legal continuations under each starting move and ends with `Total nodes: 8902`. Search is available through the [C++ interface](engine/src/search.h) and the benchmark executable.

To build the benchmark in Release:

```sh
cmake -S engine -B engine/build-release -DCMAKE_BUILD_TYPE=Release
cmake --build engine/build-release --target search_benchmark -j 4
./engine/build-release/search_benchmark
```

On Windows with MinGW, add `-G "MinGW Makefiles"` to the configure command and run `.\engine\build-release\search_benchmark.exe`.

## Repository layout

```text
engine/
  src/          Board, rules, evaluation, search, and CLI
  tests/        GoogleTest regression tests
  benchmarks/   Standalone search benchmark
docs/           Correctness reports and benchmark measurements
```

## Code and docs

- [Position and legal move generation](engine/src/position.cpp)
- [Evaluation](engine/src/evaluation.cpp), [search](engine/src/search.cpp), and [search tests](engine/tests/search_test.cpp)
- [Move-generation correctness report](docs/MOVE_GENERATION_GATE.md) and [benchmark report](docs/benchmarks.md)
- [Project vision](PROJECT_VISION.md)

## Next milestones

1. Add quiescence search so leaf evaluation can see immediate tactical replies.
2. Add iterative deepening and search limits, then improve move ordering.
3. Add position hashing, repetition handling, and a transposition table.
4. Add UCI support, then connect the engine to a playable web app.

The CLI is for engine information and perft divide for now. Search uses material-only evaluation, and playing strength has not been formally measured.

Built by [Sumit Kurmi](https://github.com/SumitKurmii), B.Tech ECE, NIT Jamshedpur.
