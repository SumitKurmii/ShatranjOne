#include <gtest/gtest.h>
#include "../src/move.h"
#include "../src/position.h"

TEST(MoveNotation, CornerSquares) {
    EXPECT_EQ(squareToString(A1), "a1");
    EXPECT_EQ(squareToString(H1), "h1");
    EXPECT_EQ(squareToString(A8), "a8");
    EXPECT_EQ(squareToString(H8), "h8");
}

TEST(MoveNotation, MiddleSquares) {
    EXPECT_EQ(squareToString(E2), "e2");
    EXPECT_EQ(squareToString(D4), "d4");
    EXPECT_EQ(squareToString(G6), "g6");
    EXPECT_EQ(squareToString(F7), "f7");
}

TEST(MoveNotation, All64Squares) {
    for (int rank = 0; rank < 8; rank++) {
        for (int file = 0; file < 8; file++) {
            std::string expected;
            expected += "abcdefgh"[file];
            expected += "12345678"[rank];

            EXPECT_EQ(squareToString(rank * 8 + file),
                      expected);
        }
    }
}

TEST(MoveNotation, InvalidSquares) {
    EXPECT_EQ(squareToString(-1), "");
    EXPECT_EQ(squareToString(64), "");
    EXPECT_EQ(squareToString(100), "");
}

TEST(MoveNotation, NormalMoves) {
    EXPECT_EQ(moveToString({E2, E3}), "e2e3");
    EXPECT_EQ(moveToString({G1, F3}), "g1f3");
    EXPECT_EQ(moveToString({E4, D5}), "e4d5");
}

TEST(MoveNotation, DoublePawnPush) {
    EXPECT_EQ(moveToString(
        {E2, E4, DOUBLE_PAWN_PUSH}), "e2e4");

    EXPECT_EQ(moveToString(
        {E7, E5, DOUBLE_PAWN_PUSH}), "e7e5");
}

TEST(MoveNotation, WhiteCastling) {
    EXPECT_EQ(moveToString(
        {E1, G1, CASTLING}), "e1g1");

    EXPECT_EQ(moveToString(
        {E1, C1, CASTLING}), "e1c1");
}

TEST(MoveNotation, BlackCastling) {
    EXPECT_EQ(moveToString(
        {E8, G8, CASTLING}), "e8g8");

    EXPECT_EQ(moveToString(
        {E8, C8, CASTLING}), "e8c8");
}

TEST(MoveNotation, EnPassant) {
    EXPECT_EQ(moveToString(
        {E5, D6, EN_PASSANT}), "e5d6");

    EXPECT_EQ(moveToString(
        {E4, D3, EN_PASSANT}), "e4d3");
}

TEST(MoveNotation, WhitePromotions) {
    EXPECT_EQ(moveToString(
        {E7, E8, PROMOTION, WQ}), "e7e8q");

    EXPECT_EQ(moveToString(
        {E7, E8, PROMOTION, WR}), "e7e8r");

    EXPECT_EQ(moveToString(
        {E7, E8, PROMOTION, WB}), "e7e8b");

    EXPECT_EQ(moveToString(
        {E7, E8, PROMOTION, WN}), "e7e8n");
}

TEST(MoveNotation, BlackPromotions) {
    EXPECT_EQ(moveToString(
        {E2, E1, PROMOTION, BQ}), "e2e1q");

    EXPECT_EQ(moveToString(
        {E2, E1, PROMOTION, BR}), "e2e1r");

    EXPECT_EQ(moveToString(
        {E2, E1, PROMOTION, BB}), "e2e1b");

    EXPECT_EQ(moveToString(
        {E2, E1, PROMOTION, BN}), "e2e1n");
}

TEST(MoveNotation, CapturePromotions) {
    EXPECT_EQ(moveToString(
        {E7, D8, PROMOTION, WQ}), "e7d8q");

    EXPECT_EQ(moveToString(
        {E2, F1, PROMOTION, BN}), "e2f1n");
}