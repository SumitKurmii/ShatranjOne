# Move-generation correctness gate — December 14, 2026

**Status: review in progress; not yet closed.**
Target: December 21, 2026 (PROJECT_VISION.md and ChessLab Master Playbook §5.1, Week 10).

## Verified baseline
- Engine and CI commit: `cea6d2e4a513e5b65d83f580ef6102d12c40025a`.
- [CI run #24](https://github.com/SumitKurmii/ShatranjOne/actions/runs/49161086720): Debug, Release and ASan/UBSan jobs successful.
- Local suite: 266/266 passed. Sanitizer logs: 266/266 passed, 33.40 s, no reported violations.
- CI #23 directly confirmed 266/266 in Debug and Release.

## Acceptance review
| Criterion | Evidence | Status |
|---|---|---|
| FEN round trips | Position tests, strict six-field and numeric parsing regressions | Pass |
| Special moves | Castling, en passant and promotion tests | Pass |
| Reference perft | Six positions, depths 1–4; 24 reference cases | Pass |
| State restoration | Make/unmake, legal filtering, perft and divide tests compare position state | Pass within tested cases |
| Illegal moves cannot alter board | Legal generator excludes illegal moves and restores temporary state; unchecked makeMove requires a correctly formed move | Partial: external validation boundary not implemented |
| Mate and stalemate | Eight game-status tests, including both colours | Pass |
| Sanitizers | CI #24 ASan and UBSan job | Pass |
| Printable divide (Week 9) | Structured sorted per-root results and 17 tests | Printing entry point pending |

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

## Remaining work
1. Add a minimal way to print perft divide counts.
2. Establish and test a validated move application boundary, or explicitly approve deferring it to external input integration. Keep existing make/unmake semantics.
3. Run regressions and all CI jobs, then update this document and close the gate.

No deadline change or scope cut approved. Search, evaluation, UCI and application development remain outside this review. The verified testing baseline is ahead of the December 21 deadline, but the gate is still open.
