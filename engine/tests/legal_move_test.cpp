#include <gtest/gtest.h>
#include "../src/position.h"
#include <algorithm>
#include <utility>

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

}

// 1. White starting position
TEST(LegalMoves, StartingPosition) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"));

    EXPECT_EQ(p.generateLegalMoves().size(), 20);
}

// 2. Black starting position
TEST(LegalMoves, BlackStartingPosition) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR b KQkq - 0 1"));

    EXPECT_EQ(p.generateLegalMoves().size(), 20);
}

// 3. Pinned white rook
TEST(LegalMoves, WhitePinnedRook) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "k3r3/8/8/8/8/8/4R3/4K3 w - - 0 1"));

    auto moves = p.generateLegalMoves();

    EXPECT_FALSE(hasMove(moves, E2, D2));
    EXPECT_FALSE(hasMove(moves, E2, F2));

    EXPECT_TRUE(hasMove(moves, E2, E3));
    EXPECT_TRUE(hasMove(moves, E2, E8));
}

// 4. Pinned black rook
TEST(LegalMoves, BlackPinnedRook) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "4k3/4r3/8/8/8/8/8/K3R3 b - - 0 1"));

    auto moves = p.generateLegalMoves();

    EXPECT_FALSE(hasMove(moves, E7, D7));
    EXPECT_FALSE(hasMove(moves, E7, F7));

    EXPECT_TRUE(hasMove(moves, E7, E6));
    EXPECT_TRUE(hasMove(moves, E7, E1));
}

// 5. Pinned knight cannot move
TEST(LegalMoves, PinnedKnight) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "k3r3/8/8/8/8/8/4N3/4K3 w - - 0 1"));

    auto moves = p.generateLegalMoves();

    for (const auto& move : moves) {
        EXPECT_NE(move.from, E2);
    }
}

// 6. King cannot enter check
TEST(LegalMoves, KingCannotEnterCheck) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "k4r2/8/8/8/8/8/8/4K3 w - - 0 1"));

    auto moves = p.generateLegalMoves();

    EXPECT_FALSE(hasMove(moves, E1, F1));
    EXPECT_FALSE(hasMove(moves, E1, F2));
    EXPECT_TRUE(hasMove(moves, E1, D1));
}

// 7. King cannot approach enemy king
TEST(LegalMoves, KingsCannotBeAdjacent) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "8/8/8/8/8/4k3/8/4K3 w - - 0 1"));

    auto moves = p.generateLegalMoves();

    EXPECT_FALSE(hasMove(moves, E1, E2));
    EXPECT_FALSE(hasMove(moves, E1, D2));
    EXPECT_FALSE(hasMove(moves, E1, F2));

    EXPECT_TRUE(hasMove(moves, E1, D1));
}

// 8. King cannot capture protected piece
TEST(LegalMoves, KingCannotCaptureProtectedPiece) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "k3r3/8/8/8/8/8/4p3/4K3 w - - 0 1"));

    EXPECT_FALSE(hasMove(
        p.generateLegalMoves(), E1, E2));
}

// 9. King can capture unprotected piece
TEST(LegalMoves, KingCanCaptureUnprotectedPiece) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "k7/8/8/8/8/8/4p3/4K3 w - - 0 1"));

    EXPECT_TRUE(hasMove(
        p.generateLegalMoves(), E1, E2));
}

// 10. Blocking a check
TEST(LegalMoves, CanBlockCheck) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "k3r3/8/8/8/8/8/3R4/4K3 w - - 0 1"));

    ASSERT_TRUE(p.isInCheck(WHITE));

    auto moves = p.generateLegalMoves();

    EXPECT_TRUE(hasMove(moves, D2, E2));
    EXPECT_FALSE(hasMove(moves, D2, D3));
}

// 11. Capturing the checking piece
TEST(LegalMoves, CanCaptureCheckingPiece) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "k7/8/8/8/8/8/3Rr3/4K3 w - - 0 1"));

    ASSERT_TRUE(p.isInCheck(WHITE));

    EXPECT_TRUE(hasMove(
        p.generateLegalMoves(), D2, E2));
}

// 12. Only king moves during double check
TEST(LegalMoves, DoubleCheck) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "k3r3/8/8/8/1b6/8/8/R3K3 w - - 0 1"));

    ASSERT_TRUE(p.isInCheck(WHITE));

    auto moves = p.generateLegalMoves();

    ASSERT_FALSE(moves.empty());

    for (const auto& move : moves) {
        EXPECT_EQ(move.from, E1);
    }
}

// 13. Legal en passant
TEST(LegalMoves, LegalEnPassant) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "7k/8/8/3pP3/8/8/8/K7 w - d6 0 2"));

    EXPECT_TRUE(hasMove(
        p.generateLegalMoves(), E5, D6, EN_PASSANT));
}

// 14. En passant exposes white king
TEST(LegalMoves, IllegalWhiteEnPassant) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "7k/8/8/r4pPK/8/8/8/8 w - f6 0 2"));

    EXPECT_TRUE(hasMove(
        p.generatePseudoLegalMoves(), G5, F6, EN_PASSANT));

    EXPECT_FALSE(hasMove(
        p.generateLegalMoves(), G5, F6, EN_PASSANT));
}

// 15. En passant exposes black king
TEST(LegalMoves, IllegalBlackEnPassant) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "8/8/8/8/R4Ppk/8/8/7K b - f3 0 2"));

    EXPECT_TRUE(hasMove(
        p.generatePseudoLegalMoves(), G4, F3, EN_PASSANT));

    EXPECT_FALSE(hasMove(
        p.generateLegalMoves(), G4, F3, EN_PASSANT));
}

// 16. Legal castling
TEST(LegalMoves, LegalCastling) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "4k3/8/8/8/8/8/8/R3K2R w KQ - 0 1"));

    auto moves = p.generateLegalMoves();

    EXPECT_TRUE(hasMove(moves, E1, G1, CASTLING));
    EXPECT_TRUE(hasMove(moves, E1, C1, CASTLING));
}

// 17. Castling through check
TEST(LegalMoves, IllegalCastling) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "k4r2/8/8/8/8/8/8/4K2R w K - 0 1"));

    EXPECT_FALSE(hasMove(
        p.generateLegalMoves(), E1, G1, CASTLING));
}

// 18. All four promotion choices
TEST(LegalMoves, LegalPromotions) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "7k/4P3/8/8/8/8/8/K7 w - - 0 1"));

    auto moves = p.generateLegalMoves();

    for (int piece : {WQ, WR, WB, WN}) {
        EXPECT_TRUE(hasMove(
            moves, E7, E8, PROMOTION, piece));
    }
}

// 19. Every generated move keeps own king safe
TEST(LegalMoves, AllGeneratedMovesKeepKingSafe) {
    Position p;

    ASSERT_TRUE(p.loadFEN(
        "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1"));

    Color originalSide = p.getSideToMove();

    auto moves = p.generateLegalMoves();

    ASSERT_FALSE(moves.empty());

    for (const auto& move : moves) {
        UndoState undo;

        p.makeMove(move, undo);

        EXPECT_FALSE(p.isInCheck(originalSide));

        p.unmakeMove(move, undo);
    }
}

// 20. Exact restoration of position state
TEST(LegalMoves, PositionRemainsUnchanged) {
    Position p;

    const char* positions[] = {
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
        "4k3/8/8/8/8/8/8/R3K2R w KQ - 7 10",
        "7k/8/8/3pP3/8/8/8/K7 w - d6 0 2",
        "7k/4P3/8/8/8/8/8/K7 w - - 0 1",
        "k3r3/8/8/8/8/8/4R3/4K3 w - - 0 1",
        "7k/8/8/8/3Pp3/8/8/K7 b - d3 0 2"
    };

    for (const char* fen : positions) {
        ASSERT_TRUE(p.loadFEN(fen));

        auto before = p.fenSerialization();

        p.generateLegalMoves();

        EXPECT_EQ(p.fenSerialization(), before);
    }
}

TEST(GameStatus, BlackCheckmated) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "7k/6Q1/5K2/8/8/8/8/8 b - - 0 1"));

    EXPECT_TRUE(p.isCheckmate());
    EXPECT_FALSE(p.isStalemate());
}

TEST(GameStatus, WhiteCheckmated) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "8/8/8/8/8/5k2/6q1/7K w - - 0 1"));

    EXPECT_TRUE(p.isCheckmate());
    EXPECT_FALSE(p.isStalemate());
}

TEST(GameStatus, BlackStalemated) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "7k/5Q2/6K1/8/8/8/8/8 b - - 0 1"));

    EXPECT_FALSE(p.isCheckmate());
    EXPECT_TRUE(p.isStalemate());
}

TEST(GameStatus, WhiteStalemated) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "8/8/8/8/8/6k1/5q2/7K w - - 0 1"));

    EXPECT_FALSE(p.isCheckmate());
    EXPECT_TRUE(p.isStalemate());
}

TEST(GameStatus, StartingPosition) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"));

    EXPECT_FALSE(p.isCheckmate());
    EXPECT_FALSE(p.isStalemate());
}

TEST(GameStatus, CheckButNotCheckmate) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "4k3/8/8/8/8/8/4R3/K7 b - - 0 1"));

    ASSERT_TRUE(p.isInCheck(BLACK));

    EXPECT_FALSE(p.isCheckmate());
    EXPECT_FALSE(p.isStalemate());
}
TEST(GameStatus, PositionUnchangedInCheck) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "4k3/8/8/8/8/8/4R3/K7 b - - 0 1"));

    const auto before = p.fenSerialization();

    p.isCheckmate();
    EXPECT_EQ(p.fenSerialization(), before);

    p.isStalemate();
    EXPECT_EQ(p.fenSerialization(), before);
}

TEST(GameStatus, PositionUnchangedWithEnPassant) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 1"));

    const auto before = p.fenSerialization();

    p.isCheckmate();
    EXPECT_EQ(p.fenSerialization(), before);

    p.isStalemate();
    EXPECT_EQ(p.fenSerialization(), before);
}

TEST(ValidatedMove, NormalMove) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"));

    UndoState undo{};

    ASSERT_TRUE(p.tryMakeMove("e2e3", undo));

    EXPECT_EQ(p.getPieceCode(E2), EMPTY);
    EXPECT_EQ(p.getPieceCode(E3), WP);
    EXPECT_EQ(p.getSideToMove(), BLACK);
    EXPECT_EQ(p.getEnPassantTargetSquare(), NO_SQUARE);
}

TEST(ValidatedMove, DoublePawnPush) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"));

    UndoState undo{};

    ASSERT_TRUE(p.tryMakeMove("e2e4", undo));

    EXPECT_EQ(p.getPieceCode(E2), EMPTY);
    EXPECT_EQ(p.getPieceCode(E4), WP);
    EXPECT_EQ(p.getSideToMove(), BLACK);
    EXPECT_EQ(p.getEnPassantTargetSquare(), E3);

    EXPECT_EQ(p.fenSerialization(),
        "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 1");
}

TEST(ValidatedMove, InvalidMovesPreserveState) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"));

    const auto before = p.fenSerialization();

    const char* invalidMoves[] = {
        "e2e5",
        "e7e5",
        "e4e5",
        "e9e4",
        "e2e2",
        "e2",
        "abcd",
        "",
        "e2e4q",
        "e2e4extra"
    };

    UndoState undo{};

    undo.capturedPiece = BP;
    undo.castlingRights.set();
    undo.enPassantTargetSquare = D6;
    undo.halfMoveClock = 7;
    undo.fullMoveNumber = 15;

    const UndoState beforeUndo = undo;

    for (const auto& move : invalidMoves) {
        SCOPED_TRACE(move);

        EXPECT_FALSE(p.tryMakeMove(move, undo));
        EXPECT_EQ(p.fenSerialization(), before);

        EXPECT_EQ(undo.capturedPiece, beforeUndo.capturedPiece);
        EXPECT_EQ(undo.castlingRights, beforeUndo.castlingRights);
        EXPECT_EQ(undo.enPassantTargetSquare,
                  beforeUndo.enPassantTargetSquare);
        EXPECT_EQ(undo.halfMoveClock, beforeUndo.halfMoveClock);
        EXPECT_EQ(undo.fullMoveNumber, beforeUndo.fullMoveNumber);
    }
}

TEST(ValidatedMove, RejectPinnedPieceMove) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "k3r3/8/8/8/8/8/4R3/4K3 w - - 0 1"));

    UndoState undo{};
    const auto before = p.fenSerialization();

    EXPECT_FALSE(p.tryMakeMove("e2d2", undo));
    EXPECT_EQ(p.fenSerialization(), before);
}

TEST(ValidatedMove, Castling) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "4k3/8/8/8/8/8/8/R3K2R w KQ - 0 1"));

    UndoState undo{};

    ASSERT_TRUE(p.tryMakeMove("e1g1", undo));

    EXPECT_EQ(p.getPieceCode(G1), WK);
    EXPECT_EQ(p.getPieceCode(F1), WR);
    EXPECT_EQ(p.getPieceCode(E1), EMPTY);
    EXPECT_EQ(p.getPieceCode(H1), EMPTY);

    EXPECT_FALSE(p.getCastlingRights(0));
    EXPECT_FALSE(p.getCastlingRights(1));
    EXPECT_EQ(p.getSideToMove(), BLACK);
}

TEST(ValidatedMove, IllegalCastling) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "k4r2/8/8/8/8/8/8/4K2R w K - 0 1"));

    UndoState undo{};
    const auto before = p.fenSerialization();

    EXPECT_FALSE(p.tryMakeMove("e1g1", undo));
    EXPECT_EQ(p.fenSerialization(), before);
}

TEST(ValidatedMove, EnPassant) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "7k/8/8/3pP3/8/8/8/K7 w - d6 0 2"));

    UndoState undo{};

    ASSERT_TRUE(p.tryMakeMove("e5d6", undo));

    EXPECT_EQ(p.getPieceCode(E5), EMPTY);
    EXPECT_EQ(p.getPieceCode(D5), EMPTY);
    EXPECT_EQ(p.getPieceCode(D6), WP);
    EXPECT_EQ(undo.capturedPiece, BP);
    EXPECT_EQ(p.getEnPassantTargetSquare(), NO_SQUARE);
}

TEST(ValidatedMove, IllegalEnPassant) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "7k/8/8/r4pPK/8/8/8/8 w - f6 0 2"));

    UndoState undo{};
    const auto before = p.fenSerialization();

    EXPECT_FALSE(p.tryMakeMove("g5f6", undo));
    EXPECT_EQ(p.fenSerialization(), before);
}

TEST(ValidatedMove, AllPromotionChoices) {
    const std::pair<std::string, int> promotions[] = {
        {"e7e8q", WQ},
        {"e7e8r", WR},
        {"e7e8b", WB},
        {"e7e8n", WN}
    };

    for (const auto& [move, piece] : promotions) {
        SCOPED_TRACE(move);

        Position p;
        ASSERT_TRUE(p.loadFEN(
            "7k/4P3/8/8/8/8/8/K7 w - - 0 1"));

        UndoState undo{};

        ASSERT_TRUE(p.tryMakeMove(move, undo));

        EXPECT_EQ(p.getPieceCode(E7), EMPTY);
        EXPECT_EQ(p.getPieceCode(E8), piece);
        EXPECT_EQ(p.getSideToMove(), BLACK);
    }
}

TEST(ValidatedMove, InvalidPromotion) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "7k/4P3/8/8/8/8/8/K7 w - - 0 1"));

    UndoState undo{};
    const auto before = p.fenSerialization();

    EXPECT_FALSE(p.tryMakeMove("e7e8", undo));
    EXPECT_EQ(p.fenSerialization(), before);

    EXPECT_FALSE(p.tryMakeMove("e7e8k", undo));
    EXPECT_EQ(p.fenSerialization(), before);
}

TEST(ValidatedMove, MakeAndUnmake) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"));

    UndoState undo{};
    const auto before = p.fenSerialization();

    ASSERT_TRUE(p.tryMakeMove("e2e4", undo));

    Move move{E2, E4, DOUBLE_PAWN_PUSH};

    p.unmakeMove(move, undo);

    EXPECT_EQ(p.fenSerialization(), before);
}

TEST(ValidatedMove, ConsecutiveMoves) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"));

    UndoState undo1{};
    UndoState undo2{};
    UndoState undo3{};

    ASSERT_TRUE(p.tryMakeMove("e2e4", undo1));
    ASSERT_TRUE(p.tryMakeMove("e7e5", undo2));
    ASSERT_TRUE(p.tryMakeMove("g1f3", undo3));

    EXPECT_EQ(p.getPieceCode(E4), WP);
    EXPECT_EQ(p.getPieceCode(E5), BP);
    EXPECT_EQ(p.getPieceCode(F3), WN);
    EXPECT_EQ(p.getSideToMove(), BLACK);
    EXPECT_EQ(p.getFullMoveNumber(), 2);
}