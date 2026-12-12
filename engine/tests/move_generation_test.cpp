#include <gtest/gtest.h>
#include "../src/position.h"

#include <algorithm>

namespace {

bool hasMove(const std::vector<Move>& moves,
             int from, int to,
             MoveType type = NORMAL,
             int promotion = 0) {

    return std::any_of(moves.begin(), moves.end(),
        [&](const Move& m) {
            return m.from == from &&
                   m.to == to &&
                   m.type == type &&
                   m.promotion == promotion;
        });
}

int countMovesFrom(const std::vector<Move>& moves,
                   int from) {

    return std::count_if(moves.begin(), moves.end(),
        [&](const Move& m) {
            return m.from == from;
        });
}

}

TEST(MoveGeneration, StartingPosition) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"));

    auto moves = p.generatePseudoLegalMoves();

    EXPECT_EQ(moves.size(), 20);

    EXPECT_TRUE(hasMove(moves, E2, E3));
    EXPECT_TRUE(hasMove(moves, E2, E4, DOUBLE_PAWN_PUSH));
    EXPECT_TRUE(hasMove(moves, G1, F3));
    EXPECT_TRUE(hasMove(moves, G1, H3));
}

TEST(MoveGeneration, BlackStartingPosition) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR b KQkq - 0 1"));

    auto moves = p.generatePseudoLegalMoves();

    EXPECT_EQ(moves.size(), 20);
    EXPECT_TRUE(hasMove(moves, E7, E6));
    EXPECT_TRUE(hasMove(moves, E7, E5, DOUBLE_PAWN_PUSH));
}

TEST(MoveGeneration, KnightInCentre) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "7k/8/8/8/3N4/8/8/K7 w - - 0 1"));

    auto moves = p.generatePseudoLegalMoves();

    EXPECT_EQ(countMovesFrom(moves, D4), 8);
}

TEST(MoveGeneration, KnightInCorner) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "7k/8/8/8/8/8/8/N6K w - - 0 1"));

    auto moves = p.generatePseudoLegalMoves();

    EXPECT_EQ(countMovesFrom(moves, A1), 2);
    EXPECT_TRUE(hasMove(moves, A1, B3));
    EXPECT_TRUE(hasMove(moves, A1, C2));
}

TEST(MoveGeneration, KnightFriendlyAndEnemyPieces) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "7k/8/2P1p3/8/3N4/8/8/K7 w - - 0 1"));

    auto moves = p.generatePseudoLegalMoves();

    EXPECT_FALSE(hasMove(moves, D4, C6));
    EXPECT_TRUE(hasMove(moves, D4, E6));
    EXPECT_EQ(countMovesFrom(moves, D4), 7);
}

TEST(MoveGeneration, RookInCentre) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "7k/8/8/8/3R4/8/8/K7 w - - 0 1"));

    EXPECT_EQ(countMovesFrom(
        p.generatePseudoLegalMoves(), D4), 14);
}

TEST(MoveGeneration, BishopInCentre) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "6k1/8/8/8/3B4/8/8/1K6 w - - 0 1"));

    EXPECT_EQ(countMovesFrom(
        p.generatePseudoLegalMoves(), D4), 13);
}

TEST(MoveGeneration, QueenInCentre) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "6k1/8/8/8/3Q4/8/8/1K6 w - - 0 1"));

    EXPECT_EQ(countMovesFrom(
        p.generatePseudoLegalMoves(), D4), 27);
}

TEST(MoveGeneration, SlidingPieceBlockers) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "7k/8/3p4/8/3R1P2/8/8/K7 w - - 0 1"));

    auto moves = p.generatePseudoLegalMoves();

    EXPECT_TRUE(hasMove(moves, D4, D5));
    EXPECT_TRUE(hasMove(moves, D4, D6));
    EXPECT_FALSE(hasMove(moves, D4, D7));

    EXPECT_TRUE(hasMove(moves, D4, E4));
    EXPECT_FALSE(hasMove(moves, D4, F4));
    EXPECT_FALSE(hasMove(moves, D4, G4));
}

TEST(MoveGeneration, CannotCaptureEnemyKing) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "3k4/8/8/8/3R4/8/8/K7 w - - 0 1"));

    auto moves = p.generatePseudoLegalMoves();

    EXPECT_TRUE(hasMove(moves, D4, D7));
    EXPECT_FALSE(hasMove(moves, D4, D8));
}

TEST(MoveGeneration, KingInCentre) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "7k/8/8/8/3K4/8/8/8 w - - 0 1"));

    EXPECT_EQ(countMovesFrom(
        p.generatePseudoLegalMoves(), D4), 8);
}

TEST(MoveGeneration, KingPseudoLegalAttackedSquare) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "k4r2/8/8/8/8/8/8/4K3 w - - 0 1"));

    auto moves = p.generatePseudoLegalMoves();

    EXPECT_TRUE(hasMove(moves, E1, F1));
}

TEST(MoveGeneration, BlockedPawn) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "7k/8/8/8/8/4n3/4P3/K7 w - - 0 1"));

    auto moves = p.generatePseudoLegalMoves();

    EXPECT_EQ(countMovesFrom(moves, E2), 0);
}

TEST(MoveGeneration, BlockedDoublePush) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "7k/8/8/8/4n3/8/4P3/K7 w - - 0 1"));

    auto moves = p.generatePseudoLegalMoves();

    EXPECT_TRUE(hasMove(moves, E2, E3));
    EXPECT_FALSE(hasMove(moves, E2, E4, DOUBLE_PAWN_PUSH));
}

TEST(MoveGeneration, PawnCaptures) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "7k/8/8/3p1n2/4P3/8/8/K7 w - - 0 1"));

    auto moves = p.generatePseudoLegalMoves();

    EXPECT_TRUE(hasMove(moves, E4, E5));
    EXPECT_TRUE(hasMove(moves, E4, D5));
    EXPECT_TRUE(hasMove(moves, E4, F5));
    EXPECT_EQ(countMovesFrom(moves, E4), 3);
}

TEST(MoveGeneration, WhitePromotions) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "3r1r1k/4P3/8/8/8/8/8/K7 w - - 0 1"));

    auto moves = p.generatePseudoLegalMoves();

    EXPECT_EQ(countMovesFrom(moves, E7), 12);

    for (int to : {D8, E8, F8}) {
        for (int piece : {WQ, WR, WB, WN}) {
            EXPECT_TRUE(hasMove(
                moves, E7, to, PROMOTION, piece));
        }
    }
}

TEST(MoveGeneration, BlackPromotions) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "7k/8/8/8/8/8/4p3/K2R1R2 b - - 0 1"));

    auto moves = p.generatePseudoLegalMoves();

    EXPECT_EQ(countMovesFrom(moves, E2), 12);

    for (int to : {D1, E1, F1}) {
        for (int piece : {BQ, BR, BB, BN}) {
            EXPECT_TRUE(hasMove(
                moves, E2, to, PROMOTION, piece));
        }
    }
}

TEST(MoveGeneration, WhiteEnPassant) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "7k/8/8/3pP3/8/8/8/K7 w - d6 0 2"));

    auto moves = p.generatePseudoLegalMoves();

    EXPECT_TRUE(hasMove(moves, E5, D6, EN_PASSANT));
}

TEST(MoveGeneration, BlackEnPassant) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "7k/8/8/8/3Pp3/8/8/K7 b - d3 0 2"));

    auto moves = p.generatePseudoLegalMoves();

    EXPECT_TRUE(hasMove(moves, E4, D3, EN_PASSANT));
}

TEST(MoveGeneration, NoEnPassantTarget) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "7k/8/8/3pP3/8/8/8/K7 w - - 0 2"));

    EXPECT_FALSE(hasMove(
        p.generatePseudoLegalMoves(), E5, D6, EN_PASSANT));
}

TEST(MoveGeneration, WhiteCastling) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "4k3/8/8/8/8/8/8/R3K2R w KQ - 0 1"));

    auto moves = p.generatePseudoLegalMoves();

    EXPECT_TRUE(hasMove(moves, E1, G1, CASTLING));
    EXPECT_TRUE(hasMove(moves, E1, C1, CASTLING));
}

TEST(MoveGeneration, BlackCastling) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "r3k2r/8/8/8/8/8/8/4K3 b kq - 0 1"));

    auto moves = p.generatePseudoLegalMoves();

    EXPECT_TRUE(hasMove(moves, E8, G8, CASTLING));
    EXPECT_TRUE(hasMove(moves, E8, C8, CASTLING));
}

TEST(MoveGeneration, NoCastlingRights) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "4k3/8/8/8/8/8/8/R3K2R w - - 0 1"));

    auto moves = p.generatePseudoLegalMoves();

    EXPECT_FALSE(hasMove(moves, E1, G1, CASTLING));
    EXPECT_FALSE(hasMove(moves, E1, C1, CASTLING));
}

TEST(MoveGeneration, CastlingBlocked) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "4k3/8/8/8/8/8/8/RN2KB1R w KQ - 0 1"));

    auto moves = p.generatePseudoLegalMoves();

    EXPECT_FALSE(hasMove(moves, E1, G1, CASTLING));
    EXPECT_FALSE(hasMove(moves, E1, C1, CASTLING));
}

TEST(MoveGeneration, CannotCastleWhileInCheck) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "k3r3/8/8/8/8/8/8/R3K2R w KQ - 0 1"));

    auto moves = p.generatePseudoLegalMoves();

    EXPECT_FALSE(hasMove(moves, E1, G1, CASTLING));
    EXPECT_FALSE(hasMove(moves, E1, C1, CASTLING));
}

TEST(MoveGeneration, CannotCastleThroughCheck) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "k4r2/8/8/8/8/8/8/4K2R w K - 0 1"));

    EXPECT_FALSE(hasMove(
        p.generatePseudoLegalMoves(), E1, G1, CASTLING));
}

TEST(MoveGeneration, CannotCastleIntoCheck) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "k5r1/8/8/8/8/8/8/4K2R w K - 0 1"));

    EXPECT_FALSE(hasMove(
        p.generatePseudoLegalMoves(), E1, G1, CASTLING));
}

TEST(MoveGeneration, QueensideBFileMayBeAttacked) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "1r5k/8/8/8/8/8/8/R3K3 w Q - 0 1"));

    EXPECT_TRUE(hasMove(
        p.generatePseudoLegalMoves(), E1, C1, CASTLING));
}

TEST(MoveGeneration, PinnedPieceStillGeneratesMoves) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "k3r3/8/8/8/8/8/4R3/4K3 w - - 0 1"));

    EXPECT_TRUE(hasMove(
        p.generatePseudoLegalMoves(), E2, D2));
}

TEST(MoveGeneration, PositionRemainsUnchanged) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"));

    const auto before = p.fenSerialization();

    p.generatePseudoLegalMoves();

    EXPECT_EQ(p.fenSerialization(), before);
}