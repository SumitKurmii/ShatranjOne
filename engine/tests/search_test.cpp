#include <gtest/gtest.h>
#include "../src/search.h"
#include "../src/evaluation.h"

TEST(Negamax, DepthZeroEvaluation) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "4k3/8/8/8/8/8/8/3QK3 w - - 0 1"));

    EXPECT_EQ(negamax(p, 0, 0), 900);
    EXPECT_EQ(negamax(p, 0, 0), evaluate(p));
}

TEST(Negamax, BlackCheckmated) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "7k/6Q1/5K2/8/8/8/8/8 b - - 0 1"));

    EXPECT_EQ(negamax(p, 0, 0), -MATE_SCORE);
    EXPECT_EQ(negamax(p, 3, 0), -MATE_SCORE);
}

TEST(Negamax, WhiteCheckmated) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "8/8/8/8/8/5k2/6q1/7K w - - 0 1"));

    EXPECT_EQ(negamax(p, 0, 0), -MATE_SCORE);
    EXPECT_EQ(negamax(p, 3, 0), -MATE_SCORE);
}

TEST(Negamax, BlackStalemated) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "7k/5Q2/6K1/8/8/8/8/8 b - - 0 1"));

    EXPECT_EQ(negamax(p, 0, 0), 0);
    EXPECT_EQ(negamax(p, 3, 0), 0);
}

TEST(Negamax, WhiteStalemated) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "8/8/8/8/8/6k1/5q2/7K w - - 0 1"));

    EXPECT_EQ(negamax(p, 0, 0), 0);
    EXPECT_EQ(negamax(p, 3, 0), 0);
}

TEST(Negamax, MateDistance) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "7k/6Q1/5K2/8/8/8/8/8 b - - 0 1"));

    EXPECT_EQ(negamax(p, 0, 1), -MATE_SCORE + 1);
    EXPECT_EQ(negamax(p, 0, 3), -MATE_SCORE + 3);
    EXPECT_EQ(negamax(p, 0, 5), -MATE_SCORE + 5);

    EXPECT_LT(negamax(p, 0, 1), negamax(p, 0, 5));
}

TEST(Negamax, WhiteCapturesFreeQueen) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "4k3/8/8/3q4/8/8/8/3QK3 w - - 0 1"));

    EXPECT_EQ(negamax(p, 0, 0), 0);
    EXPECT_EQ(negamax(p, 1, 0), 900);
}

TEST(Negamax, BlackCapturesFreeQueen) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "4k3/8/8/3q4/8/8/8/3QK3 b - - 0 1"));

    EXPECT_EQ(negamax(p, 0, 0), 0);
    EXPECT_EQ(negamax(p, 1, 0), 900);
}

TEST(Negamax, MateInOne) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "6k1/5ppp/8/8/8/8/8/R3K3 w - - 0 1"));

    EXPECT_EQ(negamax(p, 1, 0), MATE_SCORE - 1);
    EXPECT_EQ(negamax(p, 2, 0), MATE_SCORE - 1);
}

TEST(Negamax, AvoidLosingCapture) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "3r3k/8/8/3p4/8/8/8/3Q3K w - - 0 1"));

    EXPECT_EQ(negamax(p, 0, 0), 300);
    EXPECT_EQ(negamax(p, 1, 0), 400);
    EXPECT_EQ(negamax(p, 2, 0), 300);
}

TEST(Negamax, NegativeBestScore) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "r3k3/8/8/8/8/8/8/4K3 w - - 0 1"));

    EXPECT_EQ(negamax(p, 1, 0), -500);
}

TEST(Negamax, StartingPosition) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"));

    EXPECT_EQ(negamax(p, 0, 0), 0);
    EXPECT_EQ(negamax(p, 1, 0), 0);
    EXPECT_EQ(negamax(p, 2, 0), 0);
}

TEST(Negamax, PositionPreservation) {
    const char* positions[] = {
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",

        "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1",

        "4k3/8/8/8/8/8/8/R3K2R w KQ - 7 10",

        "7k/8/8/3pP3/8/8/8/K7 w - d6 0 2",

        "7k/4P3/8/8/8/8/8/K7 w - - 0 1"
    };

    for (const auto& fen : positions) {
        SCOPED_TRACE(fen);

        Position p;
        ASSERT_TRUE(p.loadFEN(fen));

        const auto before = p.fenSerialization();

        negamax(p, 2, 0);

        EXPECT_EQ(p.fenSerialization(), before);
    }
}