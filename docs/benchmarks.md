# ShatranjOne — Engine Benchmarks

This document records measured performance improvements in the
ShatranjOne chess engine.

Benchmarks are intended to quantify algorithmic improvements while
preserving search correctness.

## Benchmark 01 — Alpha-Beta Pruning

**Date:** December 17, 2026

### Objective

Measure the effectiveness of fail-soft alpha-beta pruning compared
with exhaustive negamax search at identical search depths.

Both algorithms use the same board representation, move generator,
material evaluation and make/unmake implementation.

### Implementation

| Component | Implementation |
|---|---|
| Language | C++17 |
| Board representation | 64-square mailbox |
| Reference search | Plain negamax |
| Optimised search | Fail-soft alpha-beta |
| Evaluation | Material only |
| Search depth | Fixed depth |
| Node counting | Root, internal nodes and leaf nodes |
| Move ordering heuristics | None |
| Transposition table | None |
| Quiescence search | None |

### Benchmark Environment

| Property | Configuration |
|---|---|
| Operating system | Windows 11 |
| Compiler | GCC 16.2.0 |
| Toolchain | MinGW-w64 / MSYS2 UCRT64 |
| Build system | CMake |
| Build configuration | Release |
| Timer | std::chrono::steady_clock |
| Repetitions | 7 per algorithm per depth |
| Reported duration | Median execution time |
| Time unit | Milliseconds |
| Benchmark commit | 90cfb9d |
| Alpha-beta implementation commit | 40dfc07 |

### Test Position

Standard chess starting position.

```text
rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1
```

### Methodology

1. Load the starting position from FEN.
2. Run both algorithms at depths 1 through 4.
3. Execute each algorithm seven times per depth.
4. Measure each search independently using steady_clock.
5. Exclude FEN parsing, sorting and console output from timing.
6. Sort the seven execution times.
7. Report the median execution time.
8. Compare reported scores and visited node counts.

A total of 56 search executions are performed.

The benchmark uses a shared function-pointer interface so both
algorithms follow the same measurement procedure.

## Results

### Search Node Comparison

| Depth | Negamax | Alpha-Beta | Nodes avoided | Reduction |
|------:|--------:|-----------:|--------------:|----------:|
| 1 | 21 | 21 | 0 | 0.00% |
| 2 | 421 | 60 | 361 | 85.75% |
| 3 | 9,323 | 586 | 8,737 | 93.71% |
| 4 | 206,604 | 1,417 | 205,187 | 99.31% |

### Median Execution Time

| Depth | Negamax (ms) | Alpha-Beta (ms) | Speedup |
|------:|-------------:|----------------:|--------:|
| 1 | 0.0581 | 0.0605 | 0.96x |
| 2 | 0.7056 | 0.2155 | 3.27x |
| 3 | 21.7380 | 0.9257 | 23.48x |
| 4 | 293.9970 | 2.0741 | 141.75x |

### Search Score Comparison

| Depth | Negamax score | Alpha-Beta score | Agreement |
|------:|--------------:|-----------------:|-----------|
| 1 | 0 | 0 | Pass |
| 2 | 0 | 0 | Pass |
| 3 | 0 | 0 | Pass |
| 4 | 0 | 0 | Pass |

### Approximate Nodes Per Second

Calculated from node counts and median execution times.

| Depth | Negamax NPS | Alpha-Beta NPS |
|------:|------------:|---------------:|
| 1 | 361,446 | 347,107 |
| 2 | 596,655 | 278,422 |
| 3 | 428,880 | 633,034 |
| 4 | 702,742 | 683,188 |

## Performance Calculations

### Node reduction

```text
Reduction (%) =
    (1 - AlphaBetaNodes / NegamaxNodes) * 100
```

### Speedup

```text
Speedup = NegamaxTime / AlphaBetaTime
```

### Nodes per second

```text
NPS = Nodes / (TimeInMilliseconds / 1000)
```

## Analysis

At depth 4, alpha-beta pruning reduced the number of visited nodes
from 206,604 to 1,417 while preserving the evaluation score.

This represents:

- 205,187 fewer visited nodes.
- 99.31% node reduction.
- 99.29% reduction in median execution time.
- Approximately 141.75x measured speedup.

At depth 1, both algorithms visit the same number of nodes.
There are no deeper subtrees available for pruning.

The improvement becomes more significant at greater depths as
alpha-beta eliminates branches that cannot influence the final
search decision.

The material-only evaluation produces many equal scores in the
starting position, making equality-based cutoffs particularly
effective.

## Algorithmic Complexity

Let b represent the branching factor and d represent search depth.

| Algorithm | Time complexity |
|---|---|
| Plain negamax | O(b^d) |
| Alpha-beta worst case | O(b^d) |
| Alpha-beta ideal move ordering | O(b^(d/2)) |

Both implementations use recursive depth-first traversal.

The recursion stack grows linearly with search depth.
Because legal move vectors are retained in active recursive
calls, auxiliary storage can reach O(b * d).

Actual pruning effectiveness depends on the position,
evaluation function and move ordering.

## Correctness Verification

Plain negamax is retained as a reference implementation.

Automated alpha-beta regression tests cover:

- Score consistency against plain negamax.
- Legal and optimal root move selection.
- Checkmate detection.
- Stalemate detection.
- Depth-zero evaluation.
- Mate-distance scoring.
- Mate-in-one detection.
- Position preservation.
- Deterministic equal-score tie-breaking.
- Node counting.
- Node reduction.
- Independent search counter resets.

### Continuous Integration

Verified on commit `90cfb9d`.

| Configuration | Tests passed | CTest wall time |
|---|---:|---:|
| Debug | 335/335 | 6.53 s |
| Release | 335/335 | 2.52 s |
| ASan/UBSan | 335/335 | 39.84 s |

[GitHub Actions — CI Run #36](https://github.com/SumitKurmii/ShatranjOne/actions/runs/49888965616)

The benchmark executable compiled successfully in all three
CI configurations.

The performance measurements in this document were collected
locally. CI test-suite durations are reported separately.

## Reproducing the Benchmark

Run the following commands from the repository root.

### Windows — MinGW

```powershell
cmake -S engine -B engine/build-release -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release

cmake --build engine/build-release --target search_benchmark -j 4

.\engine\build-release\search_benchmark.exe
```

### Linux

```bash
cmake -S engine -B engine/build-release -DCMAKE_BUILD_TYPE=Release

cmake --build engine/build-release --target search_benchmark -j 4

./engine/build-release/search_benchmark
```

The Windows commands were used for the reported measurements.
The Linux reproduction commands have not been independently
executed for this benchmark.

## Limitations

- Only the standard starting position has been benchmarked.
- Search depth is limited to four plies in this benchmark.
- Execution times depend on hardware and system conditions.
- Algorithms are executed in a fixed order.
- CPU model and exact compiler optimisation flags were not recorded
  with this initial run.
- The observed speedup may differ significantly across positions.
- The benchmark measures search efficiency and does not establish
  playing strength or an Elo rating.

Future benchmark suites will include opening, middlegame,
tactical and endgame positions under comparable build conditions.

## Source Code

- [Search implementation](../engine/src/search.cpp)
- [Search interface](../engine/src/search.h)
- [Material evaluation](../engine/src/evaluation.cpp)
- [Search regression tests](../engine/tests/search_test.cpp)
- [Benchmark executable](../engine/benchmarks/search_benchmark.cpp)

## Educational References

- [Chess Programming Wiki — Negamax](https://www.chessprogramming.org/Negamax)
- [Chess Programming Wiki — Alpha-Beta](https://www.chessprogramming.org/Alpha-Beta)
- [Chess Programming Wiki — Fail-Soft](https://www.chessprogramming.org/Fail-Soft)