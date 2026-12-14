# Move-generation correctness gate — December 14, 2026

**Status: closed — December 14, 2026.**
Completed seven days ahead of target; no scope cuts or deadline changes.
Target: December 21, 2026 (PROJECT_VISION.md and ChessLab Master Playbook §5.1, Week 10).

## Verified evidence
- Final engine commit: `03960a60febeca3e18ba7518b310cbdba6e03eea`.
- Validated move application commit: `988eacc5efb636b9200e6193f2ab3a5ef275a46a` (CI #27 passed all three jobs).
- [CI run #28](https://github.com/SumitKurmii/ShatranjOne/actions/runs/49355726136): Debug, Release and ASan/UBSan completed successfully; job logs confirmed 278/278 tests in each configuration, with no reported sanitizer violations.
- Local Windows suite: 278/278 passed in 9.62 s, as reported by the developer.
- Previous baseline: 266 tests; 12 validated-move tests added.

| Configuration | Tests passed | CTest wall time |
|---|---:|---:|
| Local Windows (reported) | 278/278 | 9.62 s |
| CI Debug | 278/278 | 3.89 s |
| CI Release | 278/278 | 1.06 s |
| CI ASan/UBSan | 278/278 | 24.87 s |

Timings are suite wall times, not comparable engine benchmarks.

## Acceptance review
| Criterion | Evidence | Status |
|---|---|---|
| FEN round trips | Position tests, strict six-field and numeric parsing regressions | Pass |
| Special moves | Castling, en passant and promotion tests | Pass |
| Reference perft | Six positions, depths 1–4; 24 reference cases | Pass |
| State restoration | Make/unmake, legal filtering, perft and divide tests compare position state | Pass within tested cases |
| Illegal moves cannot alter board | `tryMakeMove()` matches coordinate notation against generated legal moves; rejection tests compare full FEN, including undo-record preservation for malformed and illegal inputs | Pass within tested cases |
| Mate and stalemate | Eight game-status tests, including both colours | Pass |
| Sanitizers | CI #28 ASan and UBSan job, 278/278 | Pass |
| Printable divide (Week 9) | 17 structured divide tests; manual CLI starting-position depths 1–4 and invalid arguments | Pass |

## Reference node counts
| Position | D1 | D2 | D3 | D4 |
|---|---:|---:|---:|---:|
| Start | 20 | 400 | 8902 | 197281 |
| Kiwipete | 48 | 2039 | 97862 | 4085603 |
| 3 | 14 | 191 | 2812 | 43238 |
| 4 | 6 | 264 | 9467 | 422333 |
| 5 | 44 | 1486 | 62379 | 2103487 |
| 6 | 46 | 2079 | 89890 | 3894594 |

Reference: https://www.chessprogramming.org/Perft_Results

## Regressions and limitations
Strict FEN token extraction rejects glued side/castling fields; numeric parsing rejects glued counters, signs, trailing characters and out-of-range integers. Regression tests are committed. No perft count discrepancy was identified in the verified reference suite. Passing tests and sanitizers do not prove correctness for every input. The raw make/unmake operations are internal primitives; callers must supply appropriate moves and matching undo records. Perft requires nonnegative depth; divide rejects negative depth and returns an empty result at zero.

## CLI smoke verification (local Windows)
- Build and engine identification succeeded.
- `divide 1`, `divide 2`, `divide 3`, `divide 4` returned 20, 400, 8902 and 197281 respectively.
- Depths `-1`, `0`, `abc`, `3abc` and `999999999999` printed errors and returned exit code 1.
- Unsupported command, missing depth and extra arguments printed the expected error messages; exit codes for these three cases were not separately recorded.
- CLI smoke checks are manual and separate from CTest; CI compiles the executable but does not exercise its CLI directly.

## Validated move boundary
`Position::tryMakeMove(const std::string&, UndoState&)` requires a valid position, rejects unmatched notation and executes the engine-generated legal move on success. The 12 tests cover ordinary moves, double pushes, malformed and illegal moves, pinned pieces, castling, en passant, all four promotion choices, undo preservation, reversal and consecutive moves. Internal make/unmake semantics are unchanged. The caller still needs the matching `Move` object to unmake a successful move; this API does not return it.

The CLI accepts only positive integer depths and does not impose an upper practical computation limit. Large valid depths may exhaust resources or overflow 64-bit node counts. The gate does not claim exhaustive correctness or full game adjudication.

## Closure and next milestone
All December 21 acceptance criteria in ChessLab §5.1 and the Week 10 gate review are satisfied within the documented test scope. Final regressions and sanitizer checks passed; this report and README record the evidence. No deadline changes or scope cuts. Evaluation, search and UCI remain unimplemented and outside this gate; the January 31, 2027 target is unchanged. Begin the next milestone only after approval.
