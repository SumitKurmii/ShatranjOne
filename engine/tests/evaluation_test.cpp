#include <gtest/gtest.h>
#include "../src/evaluation.h"

TEST(Evaluation, StartingPosition) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"));

    EXPECT_EQ(evaluate(p), 0);
}

TEST(Evaluation, OnlyKings) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "4k3/8/8/8/8/8/8/4K3 w - - 0 1"));

    EXPECT_EQ(evaluate(p), 0);
}

TEST(Evaluation, ExtraWhitePawn) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "4k3/8/8/8/8/8/P7/4K3 w - - 0 1"));

    EXPECT_EQ(evaluate(p), 100);
}

TEST(Evaluation, ExtraWhiteQueen) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "4k3/8/8/8/8/8/8/3QK3 w - - 0 1"));

    EXPECT_EQ(evaluate(p), 900);
}

TEST(Evaluation, ExtraWhiteQueenBlackToMove) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "4k3/8/8/8/8/8/8/3QK3 b - - 0 1"));

    EXPECT_EQ(evaluate(p), -900);
}

TEST(Evaluation, ExtraBlackRookWhiteToMove) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "r3k3/8/8/8/8/8/8/4K3 w - - 0 1"));

    EXPECT_EQ(evaluate(p), -500);
}

TEST(Evaluation, ExtraBlackRookBlackToMove) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "r3k3/8/8/8/8/8/8/4K3 b - - 0 1"));

    EXPECT_EQ(evaluate(p), 500);
}

TEST(Evaluation, KnightVsBishop) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "2b1k3/8/8/8/8/8/8/1N2K3 w - - 0 1"));

    EXPECT_EQ(evaluate(p), -10);
}

TEST(Evaluation, BishopVsKnight) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "1n2k3/8/8/8/8/8/8/2B1K3 w - - 0 1"));

    EXPECT_EQ(evaluate(p), 10);
}

TEST(Evaluation, ColorSymmetry) {
    Position p1, p2;

    ASSERT_TRUE(p1.loadFEN(
        "r3k3/8/8/8/8/8/8/3QK3 w - - 0 1"));

    ASSERT_TRUE(p2.loadFEN(
        "3qk3/8/8/8/8/8/8/R3K3 b - - 0 1"));

    EXPECT_EQ(evaluate(p1), 400);
    EXPECT_EQ(evaluate(p2), 400);
    EXPECT_EQ(evaluate(p1), evaluate(p2));
}

TEST(Evaluation, SideToMoveReversal) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "r3k3/8/8/8/8/8/8/3QK3 w - - 0 1"));

    int whiteScore = evaluate(p);

    p.setSideToMove(BLACK);

    int blackScore = evaluate(p);

    EXPECT_EQ(whiteScore, 400);
    EXPECT_EQ(blackScore, -400);
    EXPECT_EQ(whiteScore, -blackScore);
}

TEST(Evaluation, PositionPreservation) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1"));

    const auto before = p.fenSerialization();

    evaluate(p);

    EXPECT_EQ(p.fenSerialization(), before);
}