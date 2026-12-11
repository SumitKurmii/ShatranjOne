
#include <gtest/gtest.h>
#include "../src/position.h"

// Pawn attacks
TEST(AttackTest, WhitePawn) {
    Position pos;
    pos.setBoard(D4, WP);

    EXPECT_TRUE(pos.isSquareAttacked(C5, WHITE));
    EXPECT_TRUE(pos.isSquareAttacked(E5, WHITE));

    EXPECT_FALSE(pos.isSquareAttacked(D5, WHITE));
    EXPECT_FALSE(pos.isSquareAttacked(C3, WHITE));
    EXPECT_FALSE(pos.isSquareAttacked(E3, WHITE));
}

TEST(AttackTest, BlackPawn) {
    Position pos;
    pos.setBoard(D5, BP);

    EXPECT_TRUE(pos.isSquareAttacked(C4, BLACK));
    EXPECT_TRUE(pos.isSquareAttacked(E4, BLACK));

    EXPECT_FALSE(pos.isSquareAttacked(D4, BLACK));
    EXPECT_FALSE(pos.isSquareAttacked(C6, BLACK));
    EXPECT_FALSE(pos.isSquareAttacked(E6, BLACK));
}

TEST(AttackTest, PawnBoardEdges) {
    Position pos;
    pos.setBoard(A4, WP);
    pos.setBoard(H5, BP);

    EXPECT_TRUE(pos.isSquareAttacked(B5, WHITE));
    EXPECT_FALSE(pos.isSquareAttacked(H4, WHITE));

    EXPECT_TRUE(pos.isSquareAttacked(G4, BLACK));
    EXPECT_FALSE(pos.isSquareAttacked(A5, BLACK));
}

// Knight attacks
TEST(AttackTest, KnightAllDirections) {
    Position pos;
    pos.setBoard(D4, WN);

    for (int sq : {B3, B5, C2, C6, E2, E6, F3, F5}) {
        EXPECT_TRUE(pos.isSquareAttacked(sq, WHITE))
            << "Square: " << sq;
    }

    EXPECT_FALSE(pos.isSquareAttacked(D5, WHITE));
    EXPECT_FALSE(pos.isSquareAttacked(E5, WHITE));
}

TEST(AttackTest, KnightBoardEdges) {
    Position pos;
    pos.setBoard(A1, BN);

    for (int sq = 0; sq < 64; sq++) {
        EXPECT_EQ(
            pos.isSquareAttacked(sq, BLACK),
            sq == B3 || sq == C2
        ) << "Square: " << sq;
    }
}

TEST(AttackTest, KnightJumpsOverPieces) {
    Position pos;
    pos.setBoard(D4, WN);
    pos.setBoard(D5, WP);
    pos.setBoard(E4, BP);
    pos.setBoard(E5, BP);

    EXPECT_TRUE(pos.isSquareAttacked(F5, WHITE));
}

// Sliding pieces
TEST(AttackTest, RookDirections) {
    Position pos;
    pos.setBoard(D4, WR);

    for (int sq : {D1, D8, A4, H4}) {
        EXPECT_TRUE(pos.isSquareAttacked(sq, WHITE));
    }

    EXPECT_FALSE(pos.isSquareAttacked(E5, WHITE));
}

TEST(AttackTest, BishopDirections) {
    Position pos;
    pos.setBoard(D4, BB);

    for (int sq : {A1, A7, G1, H8}) {
        EXPECT_TRUE(pos.isSquareAttacked(sq, BLACK));
    }

    EXPECT_FALSE(pos.isSquareAttacked(D8, BLACK));
}

TEST(AttackTest, QueenDirections) {
    Position pos;
    pos.setBoard(D4, WQ);

    for (int sq : {D1, D8, A4, H4, A1, A7, G1, H8}) {
        EXPECT_TRUE(pos.isSquareAttacked(sq, WHITE));
    }

    EXPECT_FALSE(pos.isSquareAttacked(F5, WHITE));
}

TEST(AttackTest, FriendlyBlocker) {
    Position pos;
    pos.setBoard(D1, WR);
    pos.setBoard(D4, WP);

    EXPECT_TRUE(pos.isSquareAttacked(D3, WHITE));
    EXPECT_TRUE(pos.isSquareAttacked(D4, WHITE));
    EXPECT_FALSE(pos.isSquareAttacked(D5, WHITE));
    EXPECT_FALSE(pos.isSquareAttacked(D8, WHITE));
}

TEST(AttackTest, EnemyBlocker) {
    Position pos;
    pos.setBoard(D8, BR);
    pos.setBoard(D6, WP);

    EXPECT_TRUE(pos.isSquareAttacked(D6, BLACK));
    EXPECT_FALSE(pos.isSquareAttacked(D4, BLACK));
}

TEST(AttackTest, DiagonalBlocker) {
    Position pos;
    pos.setBoard(A1, WB);
    pos.setBoard(C3, BP);

    EXPECT_TRUE(pos.isSquareAttacked(C3, WHITE));
    EXPECT_FALSE(pos.isSquareAttacked(D4, WHITE));
    EXPECT_FALSE(pos.isSquareAttacked(H8, WHITE));
}

TEST(AttackTest, RookDoesNotWrapAround) {
    Position pos;
    pos.setBoard(H4, WR);

    EXPECT_TRUE(pos.isSquareAttacked(G4, WHITE));
    EXPECT_FALSE(pos.isSquareAttacked(A5, WHITE));
}

// King attacks
TEST(AttackTest, KingAdjacentSquares) {
    Position pos;
    pos.setBoard(D4, WK);

    for (int sq : {C3, D3, E3, C4, E4, C5, D5, E5}) {
        EXPECT_TRUE(pos.isSquareAttacked(sq, WHITE));
    }

    EXPECT_FALSE(pos.isSquareAttacked(D6, WHITE));
    EXPECT_FALSE(pos.isSquareAttacked(F6, WHITE));
}

TEST(AttackTest, KingBoardEdges) {
    Position pos;
    pos.setBoard(H8, BK);

    for (int sq = 0; sq < 64; sq++) {
        EXPECT_EQ(
            pos.isSquareAttacked(sq, BLACK),
            sq == G8 || sq == G7 || sq == H7
        ) << "Square: " << sq;
    }
}

// Finding kings
TEST(FindKingTest, FindsBothKings) {
    Position pos;
    pos.setBoard(E1, WK);
    pos.setBoard(D8, BK);

    EXPECT_EQ(pos.findKing(WHITE), E1);
    EXPECT_EQ(pos.findKing(BLACK), D8);
}

TEST(FindKingTest, MissingKing) {
    Position pos;

    EXPECT_EQ(pos.findKing(WHITE), NO_SQUARE);
    EXPECT_EQ(pos.findKing(BLACK), NO_SQUARE);
}

TEST(FindKingTest, KingOnBoundary) {
    Position pos;
    pos.setBoard(A1, WK);
    pos.setBoard(H8, BK);

    EXPECT_EQ(pos.findKing(WHITE), A1);
    EXPECT_EQ(pos.findKing(BLACK), H8);
}

// Check detection
TEST(CheckTest, StartingPosition) {
    Position pos;

    ASSERT_TRUE(pos.loadFEN(
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"
    ));

    EXPECT_FALSE(pos.isInCheck(WHITE));
    EXPECT_FALSE(pos.isInCheck(BLACK));
}

TEST(CheckTest, WhiteKingInCheck) {
    Position pos;

    ASSERT_TRUE(pos.loadFEN(
        "k3r3/8/8/8/8/8/8/4K3 w - - 0 1"
    ));

    EXPECT_TRUE(pos.isInCheck(WHITE));
    EXPECT_FALSE(pos.isInCheck(BLACK));
}

TEST(CheckTest, BlackKingInCheck) {
    Position pos;

    ASSERT_TRUE(pos.loadFEN(
        "4k3/8/8/8/8/8/8/K3R3 b - - 0 1"
    ));

    EXPECT_TRUE(pos.isInCheck(BLACK));
    EXPECT_FALSE(pos.isInCheck(WHITE));
}

TEST(CheckTest, BlockedCheck) {
    Position pos;

    ASSERT_TRUE(pos.loadFEN(
        "k3r3/8/8/8/4P3/8/8/4K3 w - - 0 1"
    ));

    EXPECT_FALSE(pos.isInCheck(WHITE));
}

TEST(CheckTest, DoubleCheck) {
    Position pos;

    ASSERT_TRUE(pos.loadFEN(
        "k3r3/8/8/8/1b6/8/8/4K3 w - - 0 1"
    ));

    EXPECT_TRUE(pos.isSquareAttacked(E1, BLACK));
    EXPECT_TRUE(pos.isInCheck(WHITE));

    pos.setBoard(E8, EMPTY);
    EXPECT_TRUE(pos.isInCheck(WHITE));

    pos.setBoard(E8, BR);
    pos.setBoard(B4, EMPTY);
    EXPECT_TRUE(pos.isInCheck(WHITE));
}

TEST(CheckTest, PinnedKnightStillAttacks) {
    Position pos;

    ASSERT_TRUE(pos.loadFEN(
        "k3r3/8/8/8/8/8/4N3/4K3 w - - 0 1"
    ));

    EXPECT_TRUE(pos.isSquareAttacked(F4, WHITE));
    EXPECT_FALSE(pos.isInCheck(WHITE));
}

TEST(CheckTest, MissingKing) {
    Position pos;

    EXPECT_FALSE(pos.isInCheck(WHITE));
    EXPECT_FALSE(pos.isInCheck(BLACK));
}

// Boundary validation
TEST(AttackTest, InvalidSquares) {
    Position pos;
    pos.setBoard(A1, BP);

    for (int sq : {-100, -1, 64, 100}) {
        EXPECT_FALSE(pos.isSquareAttacked(sq, WHITE));
        EXPECT_FALSE(pos.isSquareAttacked(sq, BLACK));
    }
}

TEST(AttackTest, InvalidColor) {
    Position pos;
    pos.setBoard(E8, BK);
    pos.setBoard(D5, BP);

    Color invalid = static_cast<Color>(2);

    EXPECT_FALSE(pos.isSquareAttacked(C4, invalid));
    EXPECT_EQ(pos.findKing(invalid), NO_SQUARE);
    EXPECT_FALSE(pos.isInCheck(invalid));
}

TEST(AttackTest, WrongAttackingColor) {
    Position pos;
    pos.setBoard(D4, WQ);

    EXPECT_TRUE(pos.isSquareAttacked(D8, WHITE));
    EXPECT_FALSE(pos.isSquareAttacked(D8, BLACK));
}

TEST(AttackTest, EmptyBoard) {
    Position pos;

    for (int sq = 0; sq < 64; sq++) {
        EXPECT_FALSE(pos.isSquareAttacked(sq, WHITE));
        EXPECT_FALSE(pos.isSquareAttacked(sq, BLACK));
    }
}

TEST(AttackTest, PositionRemainsUnchanged) {
    Position pos;

    ASSERT_TRUE(pos.loadFEN(
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"
    ));

    const std::string before = pos.fenSerialization();

    for (int sq = 0; sq < 64; sq++) {
        pos.isSquareAttacked(sq, WHITE);
        pos.isSquareAttacked(sq, BLACK);
    }

    pos.findKing(WHITE);
    pos.findKing(BLACK);
    pos.isInCheck(WHITE);
    pos.isInCheck(BLACK);

    EXPECT_EQ(pos.fenSerialization(), before);
}
