#include <gtest/gtest.h>
#include "../src/perft.h"

TEST(Perft, DepthZero) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"));

    EXPECT_EQ(perft(p, 0), 1ULL);
}

struct PerftCase {
    const char* fen;
    int depth;
    std::uint64_t expected;
};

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

        PerftCase{POS3, 1, 14},
        PerftCase{POS3, 2, 191},
        PerftCase{POS3, 3, 2812},

        PerftCase{POS4, 1, 6},
        PerftCase{POS4, 2, 264},
        PerftCase{POS4, 3, 9467},

        PerftCase{POS5, 1, 44},
        PerftCase{POS5, 2, 1486},
        PerftCase{POS5, 3, 62379},

        PerftCase{POS6, 1, 46},
        PerftCase{POS6, 2, 2079},
        PerftCase{POS6, 3, 89890},

        PerftCase{KIWIPETE, 4, 4085603},
         PerftCase{POS3, 4, 43238},
          PerftCase{POS4, 4, 422333},
           PerftCase{POS5, 4, 2103487},
           PerftCase{POS6, 4, 3894594}
    )
);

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