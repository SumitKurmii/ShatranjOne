#include <gtest/gtest.h>
#include "../src/perft.h"
#include <algorithm>
#include <stdexcept>
#include <set>
#include <map>

// ============================================================
// REFERENCE POSITIONS
// ============================================================

namespace {

constexpr const char* START =
    "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";

constexpr const char* KIWIPETE =
    "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1";

constexpr const char* POS3 =
    "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1";

constexpr const char* POS4 =
    "r3k2r/Pppp1ppp/1b3nbN/nP6/BBP1P3/q4N2/Pp1P2PP/R2Q1RK1 w kq - 0 1";

constexpr const char* POS5 =
    "rnbq1k1r/pp1Pbppp/2p5/8/2B5/8/PPP1NnPP/RNBQK2R w KQ - 1 8";

constexpr const char* POS6 =
    "r4rk1/1pp1qppp/p1np1n2/2b1p1B1/2B1P1b1/P1NP1N2/1PP1QPPP/R4RK1 w - - 0 10";

}

struct PerftCase {
    const char* fen;
    int depth;
    std::uint64_t expected;
};

// ============================================================
// 1. BASIC PERFT TESTS
// ============================================================

TEST(Perft, DepthZero) {
    Position p;
    ASSERT_TRUE(p.loadFEN(START));

    EXPECT_EQ(perft(p, 0), 1ULL);
}

TEST(Perft, Checkmate) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "7k/6Q1/5K2/8/8/8/8/8 b - - 0 1"));

    ASSERT_TRUE(p.isInCheck(BLACK));

    EXPECT_EQ(perft(p, 0), 1ULL);
    EXPECT_EQ(perft(p, 1), 0ULL);
    EXPECT_EQ(perft(p, 2), 0ULL);
}

TEST(Perft, Stalemate) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "7k/5Q2/6K1/8/8/8/8/8 b - - 0 1"));

    ASSERT_FALSE(p.isInCheck(BLACK));

    EXPECT_EQ(perft(p, 0), 1ULL);
    EXPECT_EQ(perft(p, 1), 0ULL);
    EXPECT_EQ(perft(p, 2), 0ULL);
}

// ============================================================
// 2. REFERENCE PERFT TESTS
// ============================================================

class PerftReferenceTest
    : public testing::TestWithParam<PerftCase> {};

TEST_P(PerftReferenceTest, NodeCount) {
    const auto& test = GetParam();

    Position p;
    ASSERT_TRUE(p.loadFEN(test.fen));

    const auto before = p.fenSerialization();

    EXPECT_EQ(perft(p, test.depth), test.expected)
        << "FEN: " << test.fen
        << "\nDepth: " << test.depth;

    EXPECT_EQ(p.fenSerialization(), before);
}

INSTANTIATE_TEST_SUITE_P(
    ReferencePositions,
    PerftReferenceTest,
    testing::Values(
        PerftCase{START, 1, 20},
        PerftCase{START, 2, 400},
        PerftCase{START, 3, 8902},
        PerftCase{START, 4, 197281},

        PerftCase{KIWIPETE, 1, 48},
        PerftCase{KIWIPETE, 2, 2039},
        PerftCase{KIWIPETE, 3, 97862},
        PerftCase{KIWIPETE, 4, 4085603},

        PerftCase{POS3, 1, 14},
        PerftCase{POS3, 2, 191},
        PerftCase{POS3, 3, 2812},
        PerftCase{POS3, 4, 43238},

        PerftCase{POS4, 1, 6},
        PerftCase{POS4, 2, 264},
        PerftCase{POS4, 3, 9467},
        PerftCase{POS4, 4, 422333},

        PerftCase{POS5, 1, 44},
        PerftCase{POS5, 2, 1486},
        PerftCase{POS5, 3, 62379},
        PerftCase{POS5, 4, 2103487},

        PerftCase{POS6, 1, 46},
        PerftCase{POS6, 2, 2079},
        PerftCase{POS6, 3, 89890},
        PerftCase{POS6, 4, 3894594}
    )
);

// ============================================================
// 3. PERFT DIVIDE DEPTH AND TERMINAL POSITION TESTS
// ============================================================

TEST(PerftDivide, DepthZero) {
    Position p;
    ASSERT_TRUE(p.loadFEN(START));

    const auto before = p.fenSerialization();

    EXPECT_TRUE(perftDivide(p, 0).empty());
    EXPECT_EQ(p.fenSerialization(), before);
}

TEST(PerftDivide, NegativeDepth) {
    Position p;
    ASSERT_TRUE(p.loadFEN(START));

    const auto before = p.fenSerialization();

    EXPECT_THROW(
        perftDivide(p, -1),
        std::invalid_argument
    );

    EXPECT_EQ(p.fenSerialization(), before);
}

TEST(PerftDivide, Checkmate) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "7k/6Q1/5K2/8/8/8/8/8 b - - 0 1"));

    ASSERT_TRUE(p.isInCheck(BLACK));

    EXPECT_TRUE(perftDivide(p, 3).empty());
}

TEST(PerftDivide, Stalemate) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "7k/5Q2/6K1/8/8/8/8/8 b - - 0 1"));

    ASSERT_FALSE(p.isInCheck(BLACK));

    EXPECT_TRUE(perftDivide(p, 3).empty());
}

// ============================================================
// 4. STARTING POSITION DIVIDE TESTS
// ============================================================

TEST(PerftDivide, StartingPositionDepthOne) {
    Position p;
    ASSERT_TRUE(p.loadFEN(START));

    auto results = perftDivide(p, 1);

    ASSERT_EQ(results.size(), 20U);

    for (const auto& entry : results) {
        EXPECT_EQ(entry.second, 1ULL);
    }
}

TEST(PerftDivide, StartingPositionDepthTwo) {
    Position p;
    ASSERT_TRUE(p.loadFEN(START));

    auto results = perftDivide(p, 2);

    ASSERT_EQ(results.size(), 20U);

    for (const auto& entry : results) {
        EXPECT_EQ(entry.second, 20ULL);
    }
}

TEST(PerftDivide, StartingPositionDepthThree) {
    Position p;
    ASSERT_TRUE(p.loadFEN(START));

    auto results = perftDivide(p, 3);

    ASSERT_EQ(results.size(), 20U);

    std::map<std::string, std::uint64_t> counts(
        results.begin(), results.end());

    ASSERT_EQ(counts.size(), 20U);

    ASSERT_EQ(counts.count("e2e4"), 1U);
    ASSERT_EQ(counts.count("d2d4"), 1U);
    ASSERT_EQ(counts.count("g1f3"), 1U);

    EXPECT_EQ(counts.at("e2e4"), 600ULL);
    EXPECT_EQ(counts.at("d2d4"), 560ULL);
    EXPECT_EQ(counts.at("g1f3"), 440ULL);
}

// ============================================================
// 5. SORTING, UNIQUENESS AND POSITION RESTORATION
// ============================================================

TEST(PerftDivide, SortedResults) {
    Position p;
    ASSERT_TRUE(p.loadFEN(START));

    auto results = perftDivide(p, 2);

    ASSERT_EQ(results.size(), 20U);

    EXPECT_TRUE(std::is_sorted(
        results.begin(),
        results.end(),
        [](const auto& a, const auto& b) {
            return a.first < b.first;
        }
    ));
}

TEST(PerftDivide, UniqueMoveNotation) {
    Position p;
    ASSERT_TRUE(p.loadFEN(KIWIPETE));

    auto results = perftDivide(p, 2);

    ASSERT_EQ(results.size(), 48U);

    std::set<std::string> uniqueMoves;

    for (const auto& entry : results) {
        EXPECT_TRUE(uniqueMoves.insert(entry.first).second);
    }
}

TEST(PerftDivide, PromotionNotation) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "7k/4P3/8/8/8/8/8/K7 w - - 0 1"));

    auto results = perftDivide(p, 1);

    std::set<std::string> moves;

    for (const auto& entry : results) {
        EXPECT_TRUE(moves.insert(entry.first).second);
        EXPECT_EQ(entry.second, 1ULL);
    }

    EXPECT_EQ(moves.count("e7e8q"), 1U);
    EXPECT_EQ(moves.count("e7e8r"), 1U);
    EXPECT_EQ(moves.count("e7e8b"), 1U);
    EXPECT_EQ(moves.count("e7e8n"), 1U);
}

TEST(PerftDivide, RepeatedCalls) {
    Position p;
    ASSERT_TRUE(p.loadFEN(KIWIPETE));

    const auto before = p.fenSerialization();

    auto first = perftDivide(p, 3);

    EXPECT_EQ(p.fenSerialization(), before);

    auto second = perftDivide(p, 3);

    EXPECT_EQ(first, second);
    EXPECT_EQ(p.fenSerialization(), before);
}

// ============================================================
// 6. REFERENCE DIVIDE TESTS
// ============================================================

class PerftDivideReferenceTest
    : public testing::TestWithParam<PerftCase> {};

TEST_P(PerftDivideReferenceTest, ValidateDivide) {
    const auto& test = GetParam();

    Position p;
    ASSERT_TRUE(p.loadFEN(test.fen));

    const auto before = p.fenSerialization();

    auto legalMoves = p.generateLegalMoves();
    auto results = perftDivide(p, test.depth);

    EXPECT_EQ(results.size(), legalMoves.size());

    std::set<std::string> expectedMoves;
    std::set<std::string> actualMoves;

    for (const auto& move : legalMoves) {
        expectedMoves.insert(moveToString(move));
    }

    std::uint64_t total = 0;

    for (const auto& entry : results) {
        EXPECT_TRUE(actualMoves.insert(entry.first).second);
        total += entry.second;
    }

    EXPECT_EQ(actualMoves, expectedMoves);
    EXPECT_EQ(total, test.expected);
    EXPECT_EQ(p.fenSerialization(), before);
}

INSTANTIATE_TEST_SUITE_P(
    DivideReferencePositions,
    PerftDivideReferenceTest,
    testing::Values(
        PerftCase{START, 3, 8902},
        PerftCase{KIWIPETE, 3, 97862},
        PerftCase{POS3, 3, 2812},
        PerftCase{POS4, 3, 9467},
        PerftCase{POS5, 3, 62379},
        PerftCase{POS6, 3, 89890}
    )
);