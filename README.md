# ShatranjOne

[![C++ Engine CI](https://github.com/SumitKurmii/ShatranjOne/actions/workflows/ci.yml/badge.svg)](https://github.com/SumitKurmii/ShatranjOne/actions/workflows/ci.yml)
![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![CMake](https://img.shields.io/badge/Build-CMake-064F8C?logo=cmake&logoColor=white)
![Status](https://img.shields.io/badge/Status-In%20Development-orange)

A chess engine written from scratch in C++17, built to become a full-stack chess platform for playing, reviewing and analysing games.

The engine has its own board representation, FEN parser, legal move generator, reversible move execution, evaluation and alpha-beta search. The project favours correctness, reproducible tests and measured performance over feature count.

## Status

*As of December 17, 2026 — commit [`90cfb9d`](https://github.com/SumitKurmii/ShatranjOne/commit/90cfb9dd7095c09cf50eaadb400f804b03418c3e), [CI run #36](https://github.com/SumitKurmii/ShatranjOne/actions/runs/49888965616).*

| Area | State |
|---|---|
| Position, FEN, attacks, make/unmake, legal moves, special moves | Done |
| Perft, perft divide, checkmate and stalemate detection | Done |
| Material evaluation, negamax, alpha-beta | Done |
| Search benchmark | Done (one position, see [limitations](#limitations)) |
| Search limits, iterative deepening, move ordering, quiescence | Next |
| UCI, hashing and repetition, transposition table | Planned |
| Web application, game history and review | Planned |

**Tests:** 335/335 passing in all three CI configurations.

| CI configuration | Tests passed | Suite time |
|---|---:|---:|
| Debug | 335/335 | 6.53 s |
| Release | 335/335 | 2.52 s |
| ASan + UBSan | 335/335 | 39.84 s |

The move-generation correctness gate was closed on December 14, 2026; its evidence is in [`docs/MOVE_GENERATION_GATE.md`](docs/MOVE_GENERATION_GATE.md).

## Results

### Move generation (perft, nodes at depth 4)

All six reference positions pass at depths 1-4 in the test suite. Counts are from the [Chess Programming Wiki](https://www.chessprogramming.org/Perft_Results).

| Position | Depth 4 nodes |
|---|---:|
| Starting position | 197,281 |
| Kiwipete | 4,085,603 |
| Position 3 | 43,238 |
| Position 4 | 422,333 |
| Position 5 | 2,103,487 |
| Position 6 | 3,894,594 |

### Search: alpha-beta vs plain negamax

Starting position, depth 4, material evaluation, no move ordering, Release build, median of 7 runs on Windows 11 with GCC 16.2.0 (MinGW-w64).

| | Nodes | Median time |
|---|---:|---:|
| Plain negamax | 206,604 | 294.0 ms |
| Alpha-beta | 1,417 | 2.07 ms |

Both return the same score. This benchmark uses one position, and a material-only evaluation produces many equal scores, which makes cutoffs unusually effective. Treat the numbers as a first measurement, not a general speedup. Full tables: [`docs/benchmarks.md`](docs/benchmarks.md).

## Quick start

Requirements: CMake 3.20 or newer, a C++17 compiler, and network access for the first configure (GoogleTest is fetched with CMake FetchContent).

```bash
# Linux / macOS
cmake -S engine -B engine/build -DCMAKE_BUILD_TYPE=Release
cmake --build engine/build
```

```powershell
# Windows (MinGW)
cmake -S engine -B engine/build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build engine/build
```

Use a Release build for any performance measurement. Use `-DCMAKE_BUILD_TYPE=Debug` when debugging.

**Run the tests**

```bash
ctest --test-dir engine/build --output-on-failure
ctest --test-dir engine/build -R Perft --output-on-failure   # perft only
```

**Perft divide** (per-move node counts from the starting position)

```bash
./engine/build/shatranj-one divide 3      # Windows: .\engine\build\shatranj-one.exe divide 3
```

**Search benchmark**

```bash
./engine/build/search_benchmark           # Windows: .\engine\build\search_benchmark.exe
```

Build targets: `shatranj-one` (engine), `engine_tests` (tests), `search_benchmark` (benchmark).

## Project layout

```text
ShatranjOne/
├── engine/
│   ├── src/          position, move, perft, evaluation, search, main
│   ├── tests/        GoogleTest suites (one file per module)
│   ├── benchmarks/   search_benchmark.cpp
│   └── CMakeLists.txt
├── docs/             benchmarks.md, MOVE_GENERATION_GATE.md
├── .github/workflows/ci.yml
├── PROJECT_VISION.md
└── README.md
```

| Module | Responsibility |
|---|---|
| `position` | Board state, FEN, attacks, legal moves, make/unmake, game status |
| `move` | Move representation and coordinate notation (`e2e4`, `e7e8q`) |
| `perft` | Move-tree validation and divide |
| `evaluation` | Material evaluation, relative to the side to move |
| `search` | Negamax and fail-soft alpha-beta with mate-distance scoring |

## Design decisions

- 64-square mailbox board (`a1 = 0`, `h8 = 63`) behind a Position interface; bitboards only if measurement justifies them.
- Legality by make, king-safety test and unmake; correctness is checked with perft before any search optimisation.
- Plain negamax is kept as a reference implementation, so alpha-beta results can be checked against it.
- `tryMakeMove` validates external coordinate moves against the generated legal moves; `makeMove` is an unchecked internal primitive.
- The engine is independent of the planned web application and will talk to it over UCI.

## Roadmap

- [x] Repository, build and CI (Debug, Release, ASan/UBSan)
- [x] Position, FEN, legal moves, perft and divide (gate closed Dec 14, 2026)
- [x] Evaluation, negamax, alpha-beta, first benchmark
- [ ] Search limits, iterative deepening, move ordering, quiescence
- [ ] UCI, hashing and repetition, transposition table, benchmarks and strength tests (target Jan 31, 2027)
- [ ] Deployed playable web application (target Feb 28, 2027)
- [ ] Game history and review (target Mar 31, 2027)
- [ ] Feature freeze Apr 30, 2027; documentation and demo in May 2027

Scope, decisions and deferred features are in [`PROJECT_VISION.md`](PROJECT_VISION.md).

## Limitations

- Evaluation is material only; the engine plays no usable game yet.
- No iterative deepening, time or node limits, move ordering, quiescence search, transposition table or UCI yet.
- The search does not yet handle repetition, the fifty-move rule or insufficient material.
- The benchmark covers one position on one machine; broader position sets are planned.
- CLI smoke checks are manual and are not part of the automated tests.

## Documentation

- [`PROJECT_VISION.md`](PROJECT_VISION.md) — objectives, architecture, scope, roadmap and decisions
- [`docs/benchmarks.md`](docs/benchmarks.md) — recorded benchmark results and method
- [`docs/MOVE_GENERATION_GATE.md`](docs/MOVE_GENERATION_GATE.md) — move-generation correctness gate review