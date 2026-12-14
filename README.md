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

- Local tests: **278/278 passing**
- Perft and divide tests: **44/44 passing**
- GitHub Actions: **Debug, Release and ASan/UBSan successful**
- Verified engine commit: `03960a6`
- [Verified CI run #28](https://github.com/SumitKurmii/ShatranjOne/actions/runs/49355726136)

The engine currently supports position management, legal move generation, special chess moves, reversible moves, coordinate notation, recursive perft validation, printable perft divide, validated coordinate-move application, and checkmate/stalemate detection.

The move-generation correctness gate was completed on December 14, 2026, seven days before its December 21 target. Search, evaluation and UCI are not implemented yet. Use `Position::tryMakeMove()` for external coordinate moves on a valid position; `makeMove()` remains an unchecked low-level primitive. See [correctness gate review](docs/MOVE_GENERATION_GATE.md).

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
- Validated coordinate-move application using `tryMakeMove(const std::string&, UndoState&)`, matching generated legal moves and preserving position and caller undo state on rejection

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
- Command-line divide output for the starting position, with input validation and total nodes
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
| Validated move application | 12 |
| **Total** | **278** |

CLI smoke checks were performed separately on Windows; they are not included in the 278 automated tests.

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
├── docs/
│   └── MOVE_GENERATION_GATE.md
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

Without arguments, the executable prints its name and version. To print perft divide for the standard starting position:

Windows:

```powershell
.\engine\build\shatranj-one.exe divide 3
```

Linux / macOS:

```bash
./engine/build/shatranj-one divide 3
```

The command prints each legal root move and its subtree node count, followed by `Total nodes: 8902` at depth 3. Depth must be a positive integer; malformed, out-of-range, zero or negative values, unsupported commands and incorrect argument counts are rejected. Depths 1–4 were manually verified on Windows. Very large valid depths are not bounded and may take impractical time or exceed the 64-bit node-count range. An interactive chess interface and UCI support are planned.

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

GitHub Actions configures, builds and tests the engine on Ubuntu in Debug, Release and a separate AddressSanitizer/UndefinedBehaviorSanitizer configuration. [CI #28](https://github.com/SumitKurmii/ShatranjOne/actions/runs/49355726136) passed all three jobs on engine commit `03960a6` (278/278 each), with no reported sanitizer violations.

| Configuration | Tests passed | CTest wall time |
|---|---:|---:|
| Local Windows (reported) | 278/278 | 9.62 s |
| CI Debug | 278/278 | 3.89 s |
| CI Release | 278/278 | 1.06 s |
| CI ASan/UBSan | 278/278 | 24.87 s |

These are test-suite timings, not engine performance benchmarks. The CI builds the CLI but currently does not automate CLI smoke checks.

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
- [x] Printable perft divide
- [x] Validated external move application
- [x] Final correctness gate (December 14, 2026)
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