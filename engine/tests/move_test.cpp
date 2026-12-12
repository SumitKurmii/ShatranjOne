
#include <gtest/gtest.h>
#include "../src/position.h"

struct MoveTestCase {
    std::string before;
    Move move;
    std::string after;
};

class MoveTest : public ::testing::TestWithParam<MoveTestCase> {};

TEST_P(MoveTest, MakeAndUnmake) {
    const auto& tc = GetParam();

    Position pos;
    ASSERT_TRUE(pos.loadFEN(tc.before));

    UndoState undo;

    pos.makeMove(tc.move, undo);
    EXPECT_EQ(pos.fenSerialization(), tc.after);

    pos.unmakeMove(tc.move, undo);
    EXPECT_EQ(pos.fenSerialization(), tc.before);
}

INSTANTIATE_TEST_SUITE_P(
    MoveCases,
    MoveTest,
    ::testing::Values(

        // 1. White knight move
        MoveTestCase{
            "4k3/8/8/8/8/8/8/4K1N1 w - - 5 10",
            {G1, F3},
            "4k3/8/8/8/8/5N2/8/4K3 b - - 6 10"
        },

        // 2. Black knight move
        MoveTestCase{
            "4k1n1/8/8/8/8/8/8/4K3 b - - 5 10",
            {G8, F6},
            "4k3/8/5n2/8/8/8/8/4K3 w - - 6 11"
        },

        // 3. White capture
        MoveTestCase{
            "4k3/8/8/3n4/3R4/8/8/4K3 w - - 8 10",
            {D4, D5},
            "4k3/8/8/3R4/8/8/8/4K3 b - - 0 10"
        },

        // 4. Black capture
        MoveTestCase{
            "4k3/8/8/3r4/3N4/8/8/4K3 b - - 8 10",
            {D5, D4},
            "4k3/8/8/8/3r4/8/8/4K3 w - - 0 11"
        },

        // 5. White single pawn push
        MoveTestCase{
            "4k3/8/8/8/8/8/4P3/4K3 w - - 7 10",
            {E2, E3},
            "4k3/8/8/8/8/4P3/8/4K3 b - - 0 10"
        },

        // 6. Black single pawn push
        MoveTestCase{
            "4k3/4p3/8/8/8/8/8/4K3 b - - 7 10",
            {E7, E6},
            "4k3/8/4p3/8/8/8/8/4K3 w - - 0 11"
        },

        // 7. White double pawn push
        MoveTestCase{
            "4k3/8/8/8/8/8/4P3/4K3 w - - 7 10",
            {E2, E4, DOUBLE_PAWN_PUSH},
            "4k3/8/8/8/4P3/8/8/4K3 b - e3 0 10"
        },

        // 8. Black double pawn push
        MoveTestCase{
            "4k3/4p3/8/8/8/8/8/4K3 b - - 7 10",
            {E7, E5, DOUBLE_PAWN_PUSH},
            "4k3/8/8/4p3/8/8/8/4K3 w - e6 0 11"
        },

        // 9. White en passant
        MoveTestCase{
            "4k3/8/8/3pP3/8/8/8/4K3 w - d6 0 10",
            {E5, D6, EN_PASSANT},
            "4k3/8/3P4/8/8/8/8/4K3 b - - 0 10"
        },

        // 10. Black en passant
        MoveTestCase{
            "4k3/8/8/8/3Pp3/8/8/4K3 b - d3 0 10",
            {E4, D3, EN_PASSANT},
            "4k3/8/8/8/8/3p4/8/4K3 w - - 0 11"
        },

        // 11. White promotion
        MoveTestCase{
            "k7/4P3/8/8/8/8/8/4K3 w - - 3 10",
            {E7, E8, PROMOTION, WQ},
            "k3Q3/8/8/8/8/8/8/4K3 b - - 0 10"
        },

        // 12. Black promotion
        MoveTestCase{
            "4k3/8/8/8/8/8/4p3/K7 b - - 3 10",
            {E2, E1, PROMOTION, BQ},
            "4k3/8/8/8/8/8/8/K3q3 w - - 0 11"
        },

        // 13. White promotion capture
        MoveTestCase{
            "k4r2/4P3/8/8/8/8/8/4K3 w - - 3 10",
            {E7, F8, PROMOTION, WN},
            "k4N2/8/8/8/8/8/8/4K3 b - - 0 10"
        },

        // 14. Black promotion capture
        MoveTestCase{
            "4k3/8/8/8/8/8/4p3/K4R2 b - - 3 10",
            {E2, F1, PROMOTION, BN},
            "4k3/8/8/8/8/8/8/K4n2 w - - 0 11"
        },

        // 15. White kingside castling
        MoveTestCase{
            "r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 4 10",
            {E1, G1, CASTLING},
            "r3k2r/8/8/8/8/8/8/R4RK1 b kq - 5 10"
        },

        // 16. White queenside castling
        MoveTestCase{
            "r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 4 10",
            {E1, C1, CASTLING},
            "r3k2r/8/8/8/8/8/8/2KR3R b kq - 5 10"
        },

        // 17. Black kingside castling
        MoveTestCase{
            "r3k2r/8/8/8/8/8/8/R3K2R b KQkq - 4 10",
            {E8, G8, CASTLING},
            "r4rk1/8/8/8/8/8/8/R3K2R w KQ - 5 11"
        },

        // 18. Black queenside castling
        MoveTestCase{
            "r3k2r/8/8/8/8/8/8/R3K2R b KQkq - 4 10",
            {E8, C8, CASTLING},
            "2kr3r/8/8/8/8/8/8/R3K2R w KQ - 5 11"
        },

        // 19. White king movement removes both rights
        MoveTestCase{
            "r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 4 10",
            {E1, E2},
            "r3k2r/8/8/8/8/8/4K3/R6R b kq - 5 10"
        },

        // 20. Black king movement removes both rights
        MoveTestCase{
            "r3k2r/8/8/8/8/8/8/R3K2R b KQkq - 4 10",
            {E8, E7},
            "r6r/4k3/8/8/8/8/8/R3K2R w KQ - 5 11"
        },

        // 21. White kingside rook movement
        MoveTestCase{
            "r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 4 10",
            {H1, H2},
            "r3k2r/8/8/8/8/8/7R/R3K3 b Qkq - 5 10"
        },

        // 22. White queenside rook movement
        MoveTestCase{
            "r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 4 10",
            {A1, A2},
            "r3k2r/8/8/8/8/8/R7/4K2R b Kkq - 5 10"
        },

        // 23. Black kingside rook movement
        MoveTestCase{
            "r3k2r/8/8/8/8/8/8/R3K2R b KQkq - 4 10",
            {H8, H7},
            "r3k3/7r/8/8/8/8/8/R3K2R w KQq - 5 11"
        },

        // 24. Black queenside rook movement
        MoveTestCase{
            "r3k2r/8/8/8/8/8/8/R3K2R b KQkq - 4 10",
            {A8, A7},
            "4k2r/r7/8/8/8/8/8/R3K2R w KQk - 5 11"
        },

        // 25. White rook captures black corner rook
        MoveTestCase{
            "r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 4 10",
            {A1, A8},
            "R3k2r/8/8/8/8/8/8/4K2R b Kk - 0 10"
        },

        // 26. Black rook captures white corner rook
        MoveTestCase{
            "r3k2r/8/8/8/8/8/8/R3K2R b KQkq - 4 10",
            {H8, H1},
            "r3k3/8/8/8/8/8/8/R3K2r w Qq - 0 11"
        },

        // 27. En passant opportunity expires
        MoveTestCase{
            "4k3/8/8/3pP3/8/8/8/4K1N1 w - d6 0 10",
            {G1, F3},
            "4k3/8/8/3pP3/8/5N2/8/4K3 b - - 1 10"
        },

        // 28. Rook movement must not create castling rights
        MoveTestCase{
            "4k3/8/8/8/8/8/7R/4K3 w - - 4 10",
            {H2, H1},
            "4k3/8/8/8/8/8/8/4K2R b - - 5 10"
        },

        // 29. Promotion captures a corner rook
        MoveTestCase{
            "4k2r/6P1/8/8/8/8/8/4K3 w k - 2 10",
            {G7, H8, PROMOTION, WQ},
            "4k2Q/8/8/8/8/8/8/4K3 b - - 0 10"
        },

        // 30. Ordinary pawn capture
        MoveTestCase{
            "4k3/8/3n4/4P3/8/8/8/4K3 w - - 5 10",
            {E5, D6},
            "4k3/8/3P4/8/8/8/8/4K3 b - - 0 10"
        }
    )
);

TEST(MoveSpecialTest, AllPromotionChoices) {
    for (int promotion : {WQ, WR, WB, WN, BQ, BR, BB, BN}) {
        Position pos;
        bool white = promotion > 0;

        ASSERT_TRUE(pos.loadFEN(
            white
                ? "k7/4P3/8/8/8/8/8/4K3 w - - 0 1"
                : "4k3/8/8/8/8/8/4p3/K7 b - - 0 1"
        ));

        const std::string before = pos.fenSerialization();

        Move move{
            white ? E7 : E2,
            white ? E8 : E1,
            PROMOTION,
            promotion
        };

        UndoState undo;

        pos.makeMove(move, undo);

        EXPECT_EQ(pos.getPieceCode(move.from), EMPTY);
        EXPECT_EQ(pos.getPieceCode(move.to), promotion);
        EXPECT_EQ(pos.getHalfMoveClock(), 0);
        EXPECT_EQ(pos.getSideToMove(), white ? BLACK : WHITE);

        pos.unmakeMove(move, undo);

        EXPECT_EQ(pos.fenSerialization(), before);
    }
}

TEST(MoveSpecialTest, MultipleMovesAndUndo) {
    Position pos;

    ASSERT_TRUE(pos.loadFEN(
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"
    ));

    const Move moves[] = {
        {E2, E4, DOUBLE_PAWN_PUSH},
        {E7, E5, DOUBLE_PAWN_PUSH},
        {G1, F3},
        {B8, C6},
        {F1, B5},
        {A7, A6}
    };

    UndoState undos[6];
    std::string positions[7];

    positions[0] = pos.fenSerialization();

    for (int i = 0; i < 6; i++) {
        pos.makeMove(moves[i], undos[i]);
        positions[i + 1] = pos.fenSerialization();
    }

    EXPECT_EQ(
        pos.fenSerialization(),
        "r1bqkbnr/1ppp1ppp/p1n5/1B2p3/4P3/5N2/PPPP1PPP/RNBQK2R w KQkq - 0 4"
    );

    for (int i = 5; i >= 0; i--) {
        pos.unmakeMove(moves[i], undos[i]);

        EXPECT_EQ(pos.fenSerialization(), positions[i])
            << "Failed while undoing move " << i;
    }

    EXPECT_EQ(pos.fenSerialization(), positions[0]);
}