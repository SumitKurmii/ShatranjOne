# ShatranjOne

[![C++ Engine CI](https://github.com/SumitKurmii/ShatranjOne/actions/workflows/ci.yml/badge.svg)](https://github.com/SumitKurmii/ShatranjOne/actions/workflows/ci.yml)
![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![CMake](https://img.shields.io/badge/Build-CMake-064F8C?logo=cmake&logoColor=white)
![Tests](https://img.shields.io/badge/Tests-335%20Passing-brightgreen)
![Status](https://img.shields.io/badge/Status-In%20Development-orange)

ShatranjOne is a chess engine developed from scratch in C++17, with the long-term goal of building a full-stack chess platform for playing, analysing and reviewing chess games.

The engine implements its own board representation, FEN parser, legal move generator, reversible move execution, evaluation function and recursive game-tree search.

The project prioritises correctness, algorithmic understanding, maintainability, reproducible testing and measurable performance improvements.

## Highlights

- Custom C++17 chess engine built from scratch.
- Complete legal move generation, including special chess moves.
- Perft validation against six standard reference positions.
- Material evaluation and fixed-depth negamax search.
- Fail-soft alpha-beta pruning with mate-distance scoring.
- **99.31% reduction in visited search nodes at depth 4** on the starting position.
- **141.75× measured speedup** over plain negamax in the same benchmark.
- **335 automated tests** passing across Debug, Release and sanitizer CI configurations.
- Standalone, reproducible search benchmarking executable.

The performance results above are specific to the documented starting-position benchmark.

---

## Table of Contents

- [Current Development Status](#current-development-status)
- [Project Objectives](#project-objectives)
- [Technology Stack](#technology-stack)
- [Engine Architecture](#engine-architecture)
- [Implemented Features](#implemented-features)
- [Search Algorithms](#search-algorithms)
- [Search Performance](#search-performance)
- [Reference Perft Results](#reference-perft-results)
- [Automated Testing](#automated-testing)
- [Repository Structure](#repository-structure)
- [Build Instructions](#build-instructions)
- [Run the Engine](#run-the-engine)
- [Run Tests](#run-tests)
- [Run Benchmarks](#run-benchmarks)
- [Continuous Integration](#continuous-integration)
- [Development Roadmap](#development-roadmap)
- [Planned Milestones](#planned-milestones)
- [Known Limitations](#known-limitations)
- [Engineering Principles](#engineering-principles)
- [Documentation and References](#documentation-and-references)

---

## Current Development Status

**Last updated:** December 17, 2026

**Current phase:** Chess engine search and optimisation.

| Component | Status |
|---|---|
| Board representation | Complete |
| FEN parsing and serialization | Complete |
| Attack and check detection | Complete |
| Make/unmake | Complete |
| Legal move generation | Complete |
| Special chess moves | Complete |
| Checkmate and stalemate detection | Complete |
| Perft and divide | Complete |
| Material evaluation | Complete |
| Plain negamax | Complete |
| Alpha-beta pruning | Complete |
| Initial search benchmarking | Complete |
| Quiescence search | Planned |
| Iterative deepening | Planned |
| Move ordering | Planned |
| Transposition table | Planned |
| UCI protocol | Planned |
| Web application | Planned |

### Verification

| Metric | Result |
|---|---|
| Automated tests | 335/335 passing |
| Evaluation tests | 12/12 passing |
| Search tests | 45/45 passing |
| Perft and divide tests | 44/44 passing |
| Debug CI | Passing |
| Release CI | Passing |
| ASan/UBSan CI | Passing |
| Verified commit | [`90cfb9d`](https://github.com/SumitKurmii/ShatranjOne/commit/90cfb9dd7095c09cf50eaadb400f804b03418c3e) |
| Verified workflow | [CI Run #36](https://github.com/SumitKurmii/ShatranjOne/actions/runs/49888965616) |

The move-generation correctness gate was completed on December 14, 2026.

Fixed-depth search, alpha-beta pruning and initial performance benchmarking were completed by December 17, 2026.

---

## Project Objectives

ShatranjOne is being developed to explore chess-engine programming and practical software engineering through a complete, independently implemented system.

The primary objectives are to:

- Build a custom chess engine in modern C++.
- Understand and implement game-tree search algorithms.
- Validate move generation against established reference positions.
- Measure algorithmic improvements through reproducible benchmarks.
- Maintain correctness through automated regression testing.
- Support the Universal Chess Interface (UCI) protocol.
- Integrate the engine with a full-stack web application.
- Enable game history, position analysis and move recommendations.
- Deploy a working chess platform.

See [PROJECT_VISION.md](PROJECT_VISION.md) for the complete project scope and architectural decisions.

---

## Technology Stack

### Implemented

| Technology | Purpose |
|---|---|
| C++17 | Chess engine implementation |
| CMake | Build configuration |
| GoogleTest | Unit and regression testing |
| CTest | Test discovery and execution |
| GitHub Actions | Continuous integration |
| AddressSanitizer | Memory error detection |
| UndefinedBehaviorSanitizer | Undefined behaviour detection |
| std::chrono | Performance measurement |

### Planned

| Technology | Purpose |
|---|---|
| React | Interactive chessboard and frontend |
| Node.js | Backend application and engine integration |
| Express.js | HTTP APIs |
| UCI | Communication with the chess engine |
| PostgreSQL | Persistent game storage when required |
| Docker | Application packaging and deployment |

---

## Engine Architecture

The engine is organised into separate modules for position management, move representation, move-tree validation, evaluation and search.

```text
                    Chess Engine
                          |
          +---------------+---------------+
          |               |               |
       Position          Move           Search
          |               |               |
     Board state      Coordinates      Negamax
     FEN handling     Promotions       Alpha-Beta
     Attacks          Move notation    Best move
     Legal moves                       Node counting
     Make/unmake                          |
          |                               |
          +------------+------------------+
                       |
                  Evaluation
                       |
                 Material score
```

### Core Modules

| Module | Responsibility |
|---|---|
| `position` | Board state, FEN, attacks, legal move generation and move execution |
| `move` | Move representation and coordinate notation |
| `perft` | Exhaustive move-tree validation and divide |
| `evaluation` | Material-based position evaluation |
| `search` | Negamax, alpha-beta pruning and best-move selection |
| `search_benchmark` | Search performance measurement |

### Design Decisions

- A 64-square mailbox board representation.
- Signed integers for piece encoding.
- Reversible move execution using `UndoState`.
- Recursive depth-first game-tree traversal.
- Side-to-move-relative evaluation.
- Plain negamax retained as a reference implementation.
- Separate executables for the engine, automated tests and benchmarks.
- Independent C++ engine with UCI integration planned.

The engine remains independent of the planned frontend and backend.

---

## Implemented Features

### 1. Position Management

- 64-square mailbox board representation.
- Square indexing from `a1 = 0` to `h8 = 63`.
- Signed piece encoding.
- Side-to-move tracking.
- Castling rights.
- En passant target square.
- Halfmove and fullmove counters.

#### Board Indexing

```text
       a   b   c   d   e   f   g   h

  8   56  57  58  59  60  61  62  63
  7   48  49  50  51  52  53  54  55
  6   40  41  42  43  44  45  46  47
  5   32  33  34  35  36  37  38  39
  4   24  25  26  27  28  29  30  31
  3   16  17  18  19  20  21  22  23
  2    8   9  10  11  12  13  14  15
  1    0   1   2   3   4   5   6   7
```

Square indices are calculated using zero-based file and rank values.

```cpp
index = rank * 8 + file;
```

### 2. FEN Support

- Parsing and serialization of all six FEN fields.
- Board placement and piece validation.
- King-count validation.
- Castling-rights validation.
- En passant validation.
- Transactional FEN loading.
- FEN round-trip testing.

Example starting position:

```text
rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1
```

A position must be explicitly initialised with a valid FEN before search.

`Position::resetPosition()` clears the board.

### 3. Attack and Check Detection

- Pawn, knight and king attacks.
- Bishop, rook and queen attacks.
- Directional traversal and blocker detection.
- King location.
- Check detection.
- King-safety validation.

### 4. Move Execution

- Normal moves and captures.
- Double pawn pushes.
- Castling.
- En passant.
- All four promotion choices.
- Reversible move execution using `UndoState`.
- Restoration of board state and position metadata.
- Validated coordinate-move application.

External coordinate moves should use:

```cpp
bool tryMakeMove(const std::string& moveStr, UndoState& undo);
```

This interface matches the supplied move against generated legal moves and preserves the position and caller-provided undo state when validation fails.

The lower-level `makeMove()` operation assumes that its input satisfies engine preconditions.

### 5. Move Generation

- Pseudo-legal move generation for all pieces.
- Legal move filtering using make/unmake and king safety.
- Special move generation.
- Castling safety checks.
- Pinned-piece handling.
- Check evasion.
- Double-check handling.

### 6. Move Notation

- Square-index conversion.
- Coordinate move notation.
- Promotion suffixes.

| Example | Description |
|---|---|
| `e2e4` | Pawn move |
| `g1f3` | Knight move |
| `e1g1` | White kingside castling |
| `e5d6` | Possible en passant capture |
| `e7e8q` | Queen promotion |

### 7. Game Status

- Check detection.
- Checkmate detection.
- Stalemate detection.
- Terminal-position identification during search.

### 8. Perft and Divide

- Recursive legal game-tree traversal.
- 64-bit node counting.
- Reference position validation.
- Position restoration after recursive traversal.
- Sorted per-root-move divide results.
- Promotion suffix handling.
- Command-line divide output.
- Input validation and total node calculation.

### 9. Position Evaluation

The current evaluation function uses material balance.

| Piece | Value (centipawns) |
|---|---:|
| Pawn | 100 |
| Knight | 320 |
| Bishop | 330 |
| Rook | 500 |
| Queen | 900 |
| King | 0 |

The evaluation process:

1. Calculate total White material.
2. Subtract total Black material.
3. Convert the score to the side-to-move perspective.

A positive evaluation favours the player to move.

King safety and checkmate are handled separately through legal move generation and terminal-position scoring.

### 10. Search

- Recursive negamax.
- Fail-soft alpha-beta pruning.
- Fixed-depth search.
- Root best-move selection.
- Mate-distance scoring.
- Checkmate and stalemate handling.
- Deterministic equal-score tie-breaking.
- Independent search node counting.
- Position restoration after recursive search.

### 11. Performance Benchmarking

- Standalone benchmark executable.
- Reusable function-pointer-based benchmarking.
- Independent search timing using `std::chrono::steady_clock`.
- Seven-run median execution times.
- Node-count comparison.
- Search score comparison.
- Release-build performance measurement.

---

## Search Algorithms

### Negamax

Negamax simplifies minimax by expressing evaluation from the perspective of the player to move.

Both players maximise their own evaluation.

The recursive relationship is:

```text
score(position) = max(-score(child))
```

The implementation performs exhaustive fixed-depth traversal of the legal move tree.

Plain negamax remains available as a reference for testing optimised search algorithms.

### Alpha-Beta Pruning

Alpha-beta pruning reduces unnecessary game-tree exploration by maintaining search bounds.

| Bound | Meaning |
|---|---|
| Alpha | Lower bound on the score the current search is trying to improve |
| Beta | Threshold at which further exploration becomes unnecessary |

The negamax formulation searches child positions using the transformed window:

```text
(-beta, -alpha)
```

A cutoff occurs when:

```cpp
alpha >= beta
```

The engine uses fail-soft alpha-beta pruning, allowing search results to retain scores outside the original search window.

At the root, the best score found so far improves the alpha bound for subsequent moves.

### Search Flow

```text
                Root Position
                      |
              Generate Legal Moves
                      |
              Check Terminal State
                      |
                 Check Depth
                      |
                  Make Move
                      |
              Recursive Search
                      |
                 Unmake Move
                      |
              Update Best Score
                      |
               Update Alpha
                      |
              Alpha >= Beta?
                 /       \
               Yes        No
                |          |
              Cutoff    Next Move
```

### Mate-Distance Scoring

The engine uses:

```cpp
constexpr int MATE_SCORE = 100000;
```

Terminal-position scoring:

| Position | Score |
|---|---|
| Checkmate | `-MATE_SCORE + ply` |
| Stalemate | `0` |
| Non-terminal depth-zero position | Static evaluation |

Mate-distance scoring allows the engine to prefer faster wins and delay unavoidable losses.

Terminal-state detection occurs before static depth-zero evaluation.

### Search Interface

```cpp
struct SearchResult {
    std::optional<Move> bestMove;
    int score;
    std::uint64_t nodes = 0;
};

int negamax(Position& pos, int depth, int ply);

int alphaBeta(Position& pos, int depth, int ply);

SearchResult search(Position& pos, int depth);

SearchResult searchAlphaBeta(Position& pos, int depth);
```

The search result contains:

- The selected best move, when available.
- The position evaluation score.
- The total number of visited search nodes.

Search functions assume valid positions and nonnegative depths.

### Search Invariants

- Evaluation is relative to the side to move.
- Recursive child scores are negated exactly once.
- Every successfully made search move is unmade before processing another sibling or returning from the loop.
- Root search starts at ply zero.
- Equal scores retain the first optimal root move.
- Search preserves the original position.
- Each independent search starts with a fresh node counter.
- Node counting includes the root, internal nodes and leaf nodes.

### Algorithmic Complexity

Let `b` represent the branching factor and `d` represent search depth.

| Algorithm | Time complexity |
|---|---|
| Plain negamax | O(b^d) |
| Alpha-beta worst case | O(b^d) |
| Alpha-beta ideal move ordering | O(b^(d/2)) |

Both algorithms use recursive depth-first traversal.

The recursion stack grows linearly with search depth. Since each active recursive call retains its generated move list, auxiliary storage can reach O(b × d).

Actual search performance depends on the position, move ordering and evaluation function.

---

## Search Performance

### Alpha-Beta vs Plain Negamax

The first search benchmark compares exhaustive negamax with fail-soft alpha-beta pruning using identical starting positions, evaluation functions and search depths.

### Benchmark Configuration

| Property | Configuration |
|---|---|
| Date | December 17, 2026 |
| Operating system | Windows 11 |
| Compiler | GCC 16.2.0 |
| Toolchain | MinGW-w64 / MSYS2 UCRT64 |
| Language standard | C++17 |
| Build configuration | Release |
| Position | Standard starting position |
| Search depths | 1–4 |
| Repetitions | 7 per algorithm per depth |
| Timing statistic | Median |
| Timer | `std::chrono::steady_clock` |
| Evaluation | Material only |
| Move ordering heuristics | None |
| Transposition table | None |
| Quiescence search | None |

### Node Comparison

| Depth | Negamax nodes | Alpha-Beta nodes | Nodes avoided | Reduction |
|---:|---:|---:|---:|---:|
| 1 | 21 | 21 | 0 | 0.00% |
| 2 | 421 | 60 | 361 | 85.75% |
| 3 | 9,323 | 586 | 8,737 | 93.71% |
| 4 | 206,604 | 1,417 | 205,187 | **99.31%** |

### Median Execution Time

| Depth | Negamax (ms) | Alpha-Beta (ms) | Speedup |
|---:|---:|---:|---:|
| 1 | 0.0581 | 0.0605 | 0.96× |
| 2 | 0.7056 | 0.2155 | 3.27× |
| 3 | 21.7380 | 0.9257 | 23.48× |
| 4 | 293.9970 | 2.0741 | **141.75×** |

### Score Verification

| Depth | Negamax score | Alpha-Beta score | Agreement |
|---:|---:|---:|---|
| 1 | 0 | 0 | Pass |
| 2 | 0 | 0 | Pass |
| 3 | 0 | 0 | Pass |
| 4 | 0 | 0 | Pass |

### Depth 4 Results

```text
Plain Negamax

Nodes visited : 206,604
Median time   : 293.9970 ms
Score         : 0

Alpha-Beta

Nodes visited : 1,417
Median time   : 2.0741 ms
Score         : 0
```

Alpha-beta pruning achieved:

- **205,187 fewer visited nodes.**
- **99.31% node reduction.**
- **99.29% reduction in median execution time.**
- **141.75× measured speedup.**
- Identical reported evaluation score.

These improvements were measured before introducing move-ordering heuristics, transposition tables or advanced evaluation.

### Benchmark Interpretation

At depth 1, both algorithms visit all 21 search nodes because there are no deeper subtrees available for pruning.

At greater depths, alpha-beta eliminates branches that cannot improve the search decision.

The starting position and material-only evaluation produce many equal scores, which makes equality-based cutoffs particularly effective.

The benchmark measures search efficiency. Playing strength and Elo ratings require separate evaluation through games.

### Benchmark Limitations

- Measurements currently cover one starting position.
- Results were collected on a single machine.
- Timing depends on CPU frequency, background activity and hardware.
- Algorithms are executed in a fixed order.
- The CPU model and exact compiler optimisation flags were not recorded with this initial benchmark.
- Speedup may vary significantly across different positions.
- Search depth is limited to four plies in the current benchmark executable.

Future measurements will include opening, middlegame, tactical and endgame positions.

See the [benchmark implementation](engine/benchmarks/search_benchmark.cpp).

---

## Reference Perft Results

Perft is used to validate legal move generation and reversible move execution.

The engine passes the following automated reference-position tests.

| Position | Depth 1 | Depth 2 | Depth 3 | Depth 4 |
|---|---:|---:|---:|---:|
| Starting position | 20 | 400 | 8,902 | 197,281 |
| Kiwipete | 48 | 2,039 | 97,862 | 4,085,603 |
| Position 3 | 14 | 191 | 2,812 | 43,238 |
| Position 4 | 6 | 264 | 9,467 | 422,333 |
| Position 5 | 44 | 1,486 | 62,379 | 2,103,487 |
| Position 6 | 46 | 2,079 | 89,890 | 3,894,594 |

All six reference positions pass at depths 1–4.

### Perft Nodes vs Search Nodes

Perft counts legal move sequences reaching the requested depth.

Search node counting includes the root and all visited internal and leaf nodes.

For the starting position at depth 3:

```text
Perft nodes    = 8,902

Negamax nodes  = 1 + 20 + 400 + 8,902
               = 9,323
```

This distinction is intentional.

See:

- [Perft implementation](engine/src/perft.cpp)
- [Perft regression tests](engine/tests/perft_test.cpp)
- [Move-generation correctness review](docs/MOVE_GENERATION_GATE.md)
- [Chess Programming Wiki — Perft Results](https://www.chessprogramming.org/Perft_Results)

---

## Automated Testing

The engine uses GoogleTest and CTest for automated regression testing.

### Test Coverage

| Test category | Passing tests |
|---|---:|
| Engine setup and Position/FEN | 90 |
| Attack and check detection | 30 |
| Make/unmake | 32 |
| Pseudo-legal move generation | 30 |
| Legal move filtering | 20 |
| Coordinate notation | 12 |
| Perft | 27 |
| Perft divide | 17 |
| Checkmate and stalemate | 8 |
| Validated move application | 12 |
| Material evaluation | 12 |
| Negamax | 13 |
| Root search | 20 |
| Alpha-beta pruning | 12 |
| **Total** | **335** |

### Search Regression Tests

Search tests verify:

- Material evaluation and score perspective.
- Terminal-position handling.
- Depth-zero behaviour.
- Mate-distance scoring.
- Best-move selection.
- Legal move selection.
- Position preservation.
- Deterministic tie-breaking.
- Search node counting.
- Independent counter resets.
- Score agreement between alpha-beta and negamax.
- Node reduction through pruning.

Alpha-beta score consistency is tested against plain negamax across six positions at depths 0–3.

Additional tests compare starting-position scores and node reductions through depth 4.

CLI smoke checks were performed separately on Windows and are excluded from the 335 automated tests.

---

## Repository Structure

```text
ShatranjOne/
├── .github/
│   └── workflows/
│       └── ci.yml
├── engine/
│   ├── src/
│   │   ├── main.cpp
│   │   ├── position.h
│   │   ├── position.cpp
│   │   ├── move.h
│   │   ├── move.cpp
│   │   ├── perft.h
│   │   ├── perft.cpp
│   │   ├── evaluation.h
│   │   ├── evaluation.cpp
│   │   ├── search.h
│   │   └── search.cpp
│   ├── tests/
│   │   ├── engine_test.cpp
│   │   ├── position_test.cpp
│   │   ├── attack_test.cpp
│   │   ├── move_test.cpp
│   │   ├── move_generation_test.cpp
│   │   ├── legal_move_test.cpp
│   │   ├── move_notation_test.cpp
│   │   ├── perft_test.cpp
│   │   ├── evaluation_test.cpp
│   │   └── search_test.cpp
│   ├── benchmarks/
│   │   └── search_benchmark.cpp
│   └── CMakeLists.txt
├── docs/
│   ├── MOVE_GENERATION_GATE.md
│   └── benchmarks.md
├── .gitignore
├── PROJECT_VISION.md
└── README.md
```

---

## Build Instructions

### Requirements

- C++17-compatible compiler.
- CMake.
- Supported build toolchain.
- Internet access for the initial GoogleTest download through CMake FetchContent.

GoogleTest is downloaded automatically during CMake configuration.

### Clone the Repository

```bash
git clone https://github.com/SumitKurmii/ShatranjOne.git
cd ShatranjOne
```

Run all subsequent commands from the repository root.

### Windows — MinGW

```powershell
cmake -S engine -B engine/build -G "MinGW Makefiles"
cmake --build engine/build -j 4
```

### Linux / macOS

Using a single-configuration CMake generator:

```bash
cmake -S engine -B engine/build -DCMAKE_BUILD_TYPE=Debug
cmake --build engine/build -j 4
```

### Build Targets

| Target | Purpose |
|---|---|
| `shatranj-one` | Main engine executable |
| `engine_tests` | Automated regression test executable |
| `search_benchmark` | Search performance benchmark |

Individual targets can be built independently.

```bash
cmake --build engine/build --target shatranj-one
```

```bash
cmake --build engine/build --target engine_tests
```

```bash
cmake --build engine/build --target search_benchmark
```

---

## Run the Engine

### Windows

```powershell
.\engine\build\shatranj-one.exe
```

### Linux / macOS

```bash
./engine/build/shatranj-one
```

Expected output:

```text
Shatranj One Chess Engine
Version: 0.1
```

### Perft Divide

Print the number of legal move sequences associated with each root move.

#### Windows

```powershell
.\engine\build\shatranj-one.exe divide 3
```

#### Linux / macOS

```bash
./engine/build/shatranj-one divide 3
```

The command prints each legal root move and its subtree node count, followed by:

```text
Total nodes: 8902
```

Depth must be a positive integer.

Malformed, out-of-range, zero or negative values, unsupported commands and incorrect argument counts are rejected.

Depths 1–4 were manually verified on Windows.

Very large valid depths are not bounded and may require impractical execution time or exceed the 64-bit node-count range.

The current command-line interface exposes engine information and perft divide. Search functionality is available through the C++ search interface and benchmark executable.

Interactive play and UCI communication are planned.

---

## Run Tests

### Complete Test Suite

```bash
ctest --test-dir engine/build --output-on-failure
```

### Perft Tests

```bash
ctest --test-dir engine/build -R Perft --output-on-failure
```

### Evaluation Tests

```bash
ctest --test-dir engine/build -R Evaluation --output-on-failure
```

### Negamax Tests

```bash
ctest --test-dir engine/build -R Negamax --output-on-failure
```

### Alpha-Beta Tests

```bash
ctest --test-dir engine/build -R AlphaBeta --output-on-failure
```

### All Search Tests

```bash
ctest --test-dir engine/build -R "Negamax|Search|AlphaBeta" --output-on-failure
```

---

## Run Benchmarks

Use a Release build for performance measurements.

### Windows — MinGW

```powershell
cmake -S engine -B engine/build-release -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
```

```powershell
cmake --build engine/build-release --target search_benchmark -j 4
```

```powershell
.\engine\build-release\search_benchmark.exe
```

### Linux

```bash
cmake -S engine -B engine/build-release -DCMAKE_BUILD_TYPE=Release

cmake --build engine/build-release --target search_benchmark -j 4

./engine/build-release/search_benchmark
```

### Recorded Benchmark Output

```text
Negamax | Depth: 1 | Score: 0 | Nodes: 21 | Median Time: 0.0581 ms
Alpha-Beta | Depth: 1 | Score: 0 | Nodes: 21 | Median Time: 0.0605 ms

Negamax | Depth: 2 | Score: 0 | Nodes: 421 | Median Time: 0.7056 ms
Alpha-Beta | Depth: 2 | Score: 0 | Nodes: 60 | Median Time: 0.2155 ms

Negamax | Depth: 3 | Score: 0 | Nodes: 9323 | Median Time: 21.738 ms
Alpha-Beta | Depth: 3 | Score: 0 | Nodes: 586 | Median Time: 0.9257 ms

Negamax | Depth: 4 | Score: 0 | Nodes: 206604 | Median Time: 293.997 ms
Alpha-Beta | Depth: 4 | Score: 0 | Nodes: 1417 | Median Time: 2.0741 ms
```

The output above was collected locally on Windows.

Execution times will vary across machines and runs.

### Benchmark Methodology

1. Initialise the standard starting position.
2. Execute both search algorithms at depths 1–4.
3. Perform seven searches per algorithm per depth.
4. Measure search execution using `std::chrono::steady_clock`.
5. Exclude FEN parsing, sorting and console output from the timed region.
6. Sort the recorded durations.
7. Select the median duration.
8. Report score, visited nodes and median execution time.

The benchmark performs 56 search executions in total.

### Performance Formulas

```text
Node reduction (%) =
    (1 - AlphaBetaNodes / NegamaxNodes) × 100
```

```text
Speedup =
    NegamaxMedianTime / AlphaBetaMedianTime
```

```text
Nodes per second =
    Nodes / ElapsedTimeInSeconds
```

---

## Continuous Integration

GitHub Actions automatically configures, builds and tests the engine on Ubuntu.

### CI Configurations

| Configuration | Purpose |
|---|---|
| Debug | Development and regression testing |
| Release | Optimised-build regression testing |
| ASan | Memory error detection |
| UBSan | Undefined behaviour detection |

AddressSanitizer and UndefinedBehaviorSanitizer run together in a dedicated CI job.

### Verified CI Results

**Commit:** [`90cfb9d`](https://github.com/SumitKurmii/ShatranjOne/commit/90cfb9dd7095c09cf50eaadb400f804b03418c3e)

**Workflow:** [GitHub Actions Run #36](https://github.com/SumitKurmii/ShatranjOne/actions/runs/49888965616)

| Configuration | Tests passed | CTest wall time |
|---|---:|---:|
| Debug | 335/335 | 6.53 s |
| Release | 335/335 | 2.52 s |
| ASan/UBSan | 335/335 | 39.84 s |

All three configurations completed successfully.

The benchmark executable compiled successfully in all three configurations.

CI currently verifies compilation and automated regression tests. Performance measurements and CLI smoke checks are conducted separately.

The durations in this table represent test-suite execution times.

CI runs on pushes and pull requests to `main`.

[View CI workflow](.github/workflows/ci.yml)

---

## Development Roadmap

### Phase 1 — Engine Foundation

- [x] Repository setup.
- [x] CMake build configuration.
- [x] GoogleTest and CTest integration.
- [x] GitHub Actions CI.
- [x] Debug and Release verification.
- [x] Sanitizer verification.
- [x] Position representation.
- [x] FEN parsing and serialization.

### Phase 2 — Move Generation and Correctness

- [x] Attack detection.
- [x] Check detection.
- [x] Reversible move execution.
- [x] Pseudo-legal move generation.
- [x] Legal move generation.
- [x] Castling.
- [x] En passant.
- [x] Pawn promotion.
- [x] Coordinate move notation.
- [x] Checkmate and stalemate detection.
- [x] Recursive perft.
- [x] Perft divide.
- [x] Extended reference validation.
- [x] Printable perft divide.
- [x] Validated external move application.
- [x] Move-generation correctness gate.

### Phase 3 — Search and Evaluation

- [x] Material evaluation.
- [x] Plain negamax.
- [x] Mate-distance scoring.
- [x] Root best-move selection.
- [x] Search node counting.
- [x] Fail-soft alpha-beta pruning.
- [x] Initial search performance benchmarks.
- [ ] Quiescence search.
- [ ] Iterative deepening.
- [ ] Move ordering.
- [ ] Zobrist hashing.
- [ ] Transposition table.
- [ ] Extended position benchmark suite.

### Phase 4 — Engine Communication

- [ ] UCI protocol.
- [ ] Search depth controls.
- [ ] Search time management.
- [ ] Search interruption.
- [ ] UCI-compatible interface testing.

### Phase 5 — Web Application

- [ ] React chessboard.
- [ ] Node.js backend.
- [ ] Engine process integration.
- [ ] Play against the engine.
- [ ] Game management.
- [ ] Application deployment.

### Phase 6 — Game History and Analysis

- [ ] Game history.
- [ ] Game persistence.
- [ ] PGN export.
- [ ] Move-by-move game review.
- [ ] Position analysis.
- [ ] Move recommendations.

### Phase 7 — Stabilisation and Documentation

- [ ] Extended performance benchmarking.
- [ ] Application integration testing.
- [ ] Architecture documentation.
- [ ] Deployment documentation.
- [ ] Demonstration video.
- [ ] Feature freeze and final stabilisation.

---

## Planned Milestones

| Target | Deliverable | Status |
|---|---|---|
| October 31, 2026 | Repository, reproducible builds and CI | Complete |
| December 21, 2026 | Legal move generation and perft correctness | Complete |
| January 31, 2027 | Search and UCI | In progress |
| February 28, 2027 | Deployed playable application | Planned |
| March 31, 2027 | Game history and review | Planned |
| April 30, 2027 | Feature freeze and stabilisation | Planned |
| May 2027 | Testing, benchmarks, documentation and demonstration | Planned |

---

## Known Limitations

The engine is under active development.

Current limitations include:

- Material-only position evaluation.
- Fixed-depth search.
- No quiescence search.
- No move-ordering heuristics.
- No transposition table.
- No search time management.
- No UCI protocol.
- No interactive chess interface.
- Performance benchmarks currently cover only the starting position.
- Playing strength has not been formally measured.

The engine's evaluation and search capabilities will evolve incrementally while preserving existing correctness tests.

---

## Engineering Principles

### Correctness First

Move generation and position restoration must be verified before introducing search optimisations.

### Incremental Development

Each major feature is implemented and tested independently before building further functionality on top of it.

### Reproducible Testing

Automated tests, reference positions and continuous integration are used to detect regressions.

### Measurable Optimisation

Performance claims are supported by recorded measurements, comparable build configurations and retained reference implementations.

### Separation of Concerns

Engine logic, testing infrastructure, benchmarking and application integration remain separate responsibilities.

### Maintainability

Architectural complexity and additional dependencies are introduced when justified by a concrete requirement.

### Transparent Documentation

Completed functionality, measured results, limitations and planned features are documented separately.

---

## Documentation and References

### Project Documentation

- [Project Vision](PROJECT_VISION.md)
- [Move-Generation Correctness Gate](docs/MOVE_GENERATION_GATE.md)
- [Search Benchmark Implementation](engine/benchmarks/search_benchmark.cpp)
- [Continuous Integration Workflow](.github/workflows/ci.yml)
- [Engine Performance Benchmarks](docs/benchmarks.md)

### Engine Source

- [Position Representation](engine/src/position.h)
- [Position and Move Generation](engine/src/position.cpp)
- [Move Representation](engine/src/move.h)
- [Move Implementation](engine/src/move.cpp)
- [Perft Implementation](engine/src/perft.cpp)
- [Evaluation](engine/src/evaluation.cpp)
- [Search Interface](engine/src/search.h)
- [Search Implementation](engine/src/search.cpp)

### Regression Tests

- [Position Tests](engine/tests/position_test.cpp)
- [Attack Tests](engine/tests/attack_test.cpp)
- [Move Execution Tests](engine/tests/move_test.cpp)
- [Move Generation Tests](engine/tests/move_generation_test.cpp)
- [Legal Move Tests](engine/tests/legal_move_test.cpp)
- [Perft Tests](engine/tests/perft_test.cpp)
- [Evaluation Tests](engine/tests/evaluation_test.cpp)
- [Search Tests](engine/tests/search_test.cpp)

### Educational References

- [Chess Programming Wiki](https://www.chessprogramming.org/)
- [Board Representation](https://www.chessprogramming.org/Board_Representation)
- [Forsyth-Edwards Notation](https://www.chessprogramming.org/Forsyth-Edwards_Notation)
- [Move Generation](https://www.chessprogramming.org/Move_Generation)
- [Make Move](https://www.chessprogramming.org/Make_Move)
- [Unmake Move](https://www.chessprogramming.org/Unmake_Move)
- [Perft](https://www.chessprogramming.org/Perft)
- [Perft Results](https://www.chessprogramming.org/Perft_Results)
- [Evaluation](https://www.chessprogramming.org/Evaluation)
- [Negamax](https://www.chessprogramming.org/Negamax)
- [Alpha-Beta](https://www.chessprogramming.org/Alpha-Beta)
- [Fail-Soft](https://www.chessprogramming.org/Fail-Soft)
- [Mate Score](https://www.chessprogramming.org/Mate_Score)

---

## Author

**Sumit Kurmi**

B.Tech — Electronics and Communication Engineering

National Institute of Technology Jamshedpur

- [GitHub](https://github.com/SumitKurmii)
---

ShatranjOne is an independently developed chess-engine and software engineering project focused on algorithmic understanding, correctness, performance and practical application development.