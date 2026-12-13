![C++ Engine CI](https://github.com/SumitKurmii/ShatranjOne/actions/workflows/ci.yml/badge.svg)

# ShatranjOne

ShatranjOne is a chess engine developed from scratch in C++17, with the long-term goal of building a full-stack chess platform for playing, reviewing and analysing chess games.

The project prioritises correctness, maintainability, algorithmic understanding and reproducible testing before search optimisation and application development.

## Technology Stack

### Implemented

- C++17
- CMake
- GoogleTest
- CTest
- GitHub Actions

### Planned

- React frontend
- Node.js backend
- UCI-based engine communication
- PostgreSQL for game persistence

## Current Development Status

**Last updated:** December 14, 2026

- Local tests: **266/266 passing**
- Perft and divide tests: **44/44 passing**
- GitHub Actions: **Debug, Release and ASan/UBSan successful**
- Verified engine commit: `cea6d2e`
- [Verified CI run #24](https://github.com/SumitKurmii/ShatranjOne/actions/runs/49161086720)

The engine currently supports position management, legal move generation, special chess moves, reversible moves, coordinate notation, recursive perft validation, structured perft divide, and checkmate/stalemate detection.

Search, evaluation and UCI are not implemented yet. `makeMove()` is a low-level operation requiring a valid move; arbitrary external moves must be validated before execution. The executable does not yet print perft divide results. See [correctness gate review](docs/MOVE_GENERATION_GATE.md).

## Implemented Features

### Position Management

- 64-square mailbox board representation
- Square indexing from `a1 = 0` to `h8 = 63`
- Signed piece encoding
- Side-to-move tracking
- Castling rights
- En passant target square
- Halfmove and fullmove counters

### FEN Support

- Parsing and serialization of all six FEN fields
- Board placement and piece validation
- King-count validation
- Castling-rights validation
- En passant validation
- Transactional FEN loading
- FEN round-trip testing

### Attack and Check Detection

- Pawn, knight and king attacks
- Bishop, rook and queen attacks
- Directional traversal and blocker detection
- King location
- Check detection

### Move Execution

- Normal moves and captures
- Double pawn pushes
- Castling
- En passant
- All four promotion choices
- Reversible move execution using `UndoState`
- Restoration of board state and position metadata

### Move Generation

- Pseudo-legal move generation for all pieces
- Legal move filtering using make/unmake and king safety
- Special move generation
- Castling safety checks
- Pinned-piece handling
- Check evasion and double-check handling

### Move Notation

- Square-index conversion
- Coordinate move notation
- Promotion suffixes
- Examples: `e2e4`, `e1g1`, `e5d6`, `e7e8q`

### Perft

- Recursive legal game-tree traversal
- 64-bit node counts
- Reference position validation
- Position restoration after recursive traversal
- Sorted per-root-move divide results with promotion suffixes
- Checkmate and stalemate detection for the side to move

## Reference Perft Results

The following reference counts have passed automated tests.

| Position | Depth 1 | Depth 2 | Depth 3 | Depth 4 |
|---|---:|---:|---:|---:|
| Starting position | 20 | 400 | 8,902 | 197,281 |
| Kiwipete | 48 | 2,039 | 97,862 | 4,085,603 |
| Position 3 | 14 | 191 | 2,812 | 43,238 |
| Position 4 | 6 | 264 | 9,467 | 422,333 |
| Position 5 | 44 | 1,486 | 62,379 | 2,103,487 |
| Position 6 | 46 | 2,079 | 89,890 | 3,894,594 |

All six positions pass at depths 1–4.

Reference: [Chess Programming Wiki — Perft Results](https://www.chessprogramming.org/Perft_Results).

## Automated Testing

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
| **Total** | **266** |

## Repository Structure

```text
ShatranjOne/
├── .github/
│   └── workflows/
├── engine/
│   ├── src/
│   │   ├── main.cpp
│   │   ├── position.h
│   │   ├── position.cpp
│   │   ├── move.h
│   │   ├── move.cpp
│   │   ├── perft.h
│   │   └── perft.cpp
│   ├── tests/
│   │   ├── engine_test.cpp
│   │   ├── position_test.cpp
│   │   ├── attack_test.cpp
│   │   ├── move_test.cpp
│   │   ├── move_generation_test.cpp
│   │   ├── legal_move_test.cpp
│   │   ├── move_notation_test.cpp
│   │   └── perft_test.cpp
│   └── CMakeLists.txt
├── PROJECT_VISION.md
└── README.md
```

## Build Instructions

Run the following commands from the repository root.

### Windows — MinGW

```powershell
cmake -S engine -B engine/build -G "MinGW Makefiles"
cmake --build engine/build
```

### Linux / macOS

```bash
cmake -S engine -B engine/build
cmake --build engine/build
```

Requirements: CMake 3.20 or newer, a C++17 compiler, and network access for the initial GoogleTest download through CMake FetchContent.

## Run the Engine

Windows:

```powershell
.\engine\build\shatranj-one.exe
```

Linux / macOS:

```bash
./engine/build/shatranj-one
```

The executable currently provides basic engine identification. An interactive chess interface and UCI support are planned.

## Run Tests

Run the complete test suite:

```bash
ctest --test-dir engine/build --output-on-failure
```

Run only perft tests:

```bash
ctest --test-dir engine/build -R Perft --output-on-failure
```

## Continuous Integration

GitHub Actions configures, builds and tests the engine on Ubuntu in Debug, Release and a separate AddressSanitizer/UndefinedBehaviorSanitizer configuration. CI #24 passed all three jobs; the sanitizer suite passed all 266 tests in 33.40 seconds, with no reported violations.

CI runs on pushes and pull requests to `main`.

## Development Roadmap

- [x] Repository setup and CI
- [x] Position representation and FEN
- [x] Attack and check detection
- [x] Reversible move execution
- [x] Pseudo-legal and legal move generation
- [x] Special chess moves
- [x] Coordinate move notation
- [x] Recursive perft and initial reference validation
- [x] Perft divide
- [x] Extended reference validation
- [x] Checkmate and stalemate interfaces
- [x] Sanitizer verification
- [ ] Final correctness gate (printable divide and validated external move entry point pending)
- [ ] Evaluation and search
- [ ] UCI protocol
- [ ] Web application
- [ ] Deployment
- [ ] Game history and review

## Planned Milestones

| Target | Deliverable |
|---|---|
| October 31, 2026 | Repository, reproducible builds and CI |
| December 21, 2026 | Legal move generation and perft correctness |
| January 31, 2027 | Search and UCI |
| February 28, 2027 | Deployed playable application |
| March 31, 2027 | Game history and review |
| April 30, 2027 | Feature freeze |
| May 2027 | Testing, benchmarks, documentation and demonstration |

## Engineering Principles

- Correctness before optimisation.
- Implement and test incrementally.
- Preserve position invariants.
- Avoid unnecessary dependencies and architectural complexity.
- Verify performance claims through measurements.
- Document implemented functionality separately from planned functionality.

See [PROJECT_VISION.md](PROJECT_VISION.md) for the complete project scope, architecture and development decisions.