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

TEST(Search, WhiteCapturesFreeQueen) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "4k3/8/8/3q4/8/8/8/3QK3 w - - 0 1"));

    SearchResult result = search(p, 1);

    ASSERT_TRUE(result.bestMove.has_value());
    EXPECT_EQ(moveToString(result.bestMove.value()), "d1d5");
    EXPECT_EQ(result.score, 900);
}

TEST(Search, BlackCapturesFreeQueen) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "4k3/8/8/3q4/8/8/8/3QK3 b - - 0 1"));

    SearchResult result = search(p, 1);

    ASSERT_TRUE(result.bestMove.has_value());
    EXPECT_EQ(moveToString(result.bestMove.value()), "d5d1");
    EXPECT_EQ(result.score, 900);
}

TEST(Search, MateInOne) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "6k1/5ppp/8/8/8/8/8/R3K3 w - - 0 1"));

    SearchResult result = search(p, 1);

    ASSERT_TRUE(result.bestMove.has_value());
    EXPECT_EQ(moveToString(result.bestMove.value()), "a1a8");
    EXPECT_EQ(result.score, MATE_SCORE - 1);

    UndoState undo;
    p.makeMove(result.bestMove.value(), undo);

    EXPECT_TRUE(p.isCheckmate());

    p.unmakeMove(result.bestMove.value(), undo);
}

TEST(Search, CheckmatedPosition) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "7k/6Q1/5K2/8/8/8/8/8 b - - 0 1"));

    SearchResult result = search(p, 3);

    EXPECT_FALSE(result.bestMove.has_value());
    EXPECT_EQ(result.score, -MATE_SCORE);
}

TEST(Search, StalematedPosition) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "7k/5Q2/6K1/8/8/8/8/8 b - - 0 1"));

    SearchResult result = search(p, 3);

    EXPECT_FALSE(result.bestMove.has_value());
    EXPECT_EQ(result.score, 0);
}

TEST(Search, DepthZero) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "4k3/8/8/8/8/8/8/3QK3 w - - 0 1"));

    SearchResult result = search(p, 0);

    EXPECT_FALSE(result.bestMove.has_value());
    EXPECT_EQ(result.score, 900);
}

TEST(Search, TerminalPositionAtDepthZero) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "7k/6Q1/5K2/8/8/8/8/8 b - - 0 1"));

    SearchResult result = search(p, 0);

    EXPECT_FALSE(result.bestMove.has_value());
    EXPECT_EQ(result.score, -MATE_SCORE);

    ASSERT_TRUE(p.loadFEN(
        "7k/5Q2/6K1/8/8/8/8/8 b - - 0 1"));

    result = search(p, 0);

    EXPECT_FALSE(result.bestMove.has_value());
    EXPECT_EQ(result.score, 0);
}

TEST(Search, EqualScoreRetainsFirstMove) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"));

    auto moves = p.generateLegalMoves();
    ASSERT_FALSE(moves.empty());

    SearchResult result = search(p, 1);

    ASSERT_TRUE(result.bestMove.has_value());
    EXPECT_EQ(result.score, 0);
    EXPECT_EQ(moveToString(result.bestMove.value()),
              moveToString(moves.front()));
}

TEST(Search, NegativeBestScore) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "r3k3/8/8/8/8/8/8/4K3 w - - 0 1"));

    SearchResult result = search(p, 1);

    EXPECT_TRUE(result.bestMove.has_value());
    EXPECT_EQ(result.score, -500);
}

TEST(Search, AvoidLosingCapture) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "3r3k/8/8/3p4/8/8/8/3Q3K w - - 0 1"));

    SearchResult result1 = search(p, 1);
    SearchResult result2 = search(p, 2);

    ASSERT_TRUE(result1.bestMove.has_value());
    ASSERT_TRUE(result2.bestMove.has_value());

    EXPECT_EQ(moveToString(result1.bestMove.value()), "d1d5");
    EXPECT_EQ(result1.score, 400);

    EXPECT_NE(moveToString(result2.bestMove.value()), "d1d5");
    EXPECT_EQ(result2.score, 300);
}

TEST(Search, ScoreConsistencyAndLegalMove) {
    const char* positions[] = {
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
        "4k3/8/8/3q4/8/8/8/3QK3 w - - 0 1",
        "4k3/8/8/3q4/8/8/8/3QK3 b - - 0 1",
        "6k1/5ppp/8/8/8/8/8/R3K3 w - - 0 1",
        "3r3k/8/8/3p4/8/8/8/3Q3K w - - 0 1"
    };

    for (const auto& fen : positions) {
        SCOPED_TRACE(fen);

        Position p;
        ASSERT_TRUE(p.loadFEN(fen));

        for (int depth = 1; depth <= 3; depth++) {
            SCOPED_TRACE(depth);

            auto legalMoves = p.generateLegalMoves();
            SearchResult result = search(p, depth);

            EXPECT_EQ(result.score, negamax(p, depth, 0));
            ASSERT_TRUE(result.bestMove.has_value());

            bool found = false;

            for (const Move& move : legalMoves) {
                if (moveToString(move) ==
                    moveToString(result.bestMove.value())) {
                    found = true;
                    break;
                }
            }

            ASSERT_TRUE(found);

            UndoState undo;
            p.makeMove(result.bestMove.value(), undo);

            int score = -negamax(p, depth - 1, 1);

            p.unmakeMove(result.bestMove.value(), undo);

            EXPECT_EQ(score, result.score);
        }
    }
}

TEST(Search, PositionPreservation) {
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

        search(p, 2);

        EXPECT_EQ(p.fenSerialization(), before);
    }
}

//NegamaxImpl test
TEST(Search, NodeCountDepthZero) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"));

    EXPECT_EQ(search(p, 0).nodes, 1ULL);
}

TEST(Search, NodeCountDepthOne) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"));

    EXPECT_EQ(search(p, 1).nodes, 21ULL);
}

TEST(Search, NodeCountDepthTwo) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"));

    EXPECT_EQ(search(p, 2).nodes, 421ULL);
}

TEST(Search, NodeCountDepthThree) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"));

    EXPECT_EQ(search(p, 3).nodes, 9323ULL);
}

TEST(Search, NodeCountDepthFour) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"));

    EXPECT_EQ(search(p, 4).nodes, 206604ULL);
}

TEST(Search, CheckmateNodeCount) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "7k/6Q1/5K2/8/8/8/8/8 b - - 0 1"));

    SearchResult result = search(p, 3);

    EXPECT_EQ(result.nodes, 1ULL);
    EXPECT_EQ(result.score, -MATE_SCORE);
    EXPECT_FALSE(result.bestMove.has_value());
}

TEST(Search, StalemateNodeCount) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "7k/5Q2/6K1/8/8/8/8/8 b - - 0 1"));

    SearchResult result = search(p, 3);

    EXPECT_EQ(result.nodes, 1ULL);
    EXPECT_EQ(result.score, 0);
    EXPECT_FALSE(result.bestMove.has_value());
}

TEST(Search, NodeCounterResets) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"));

    SearchResult first = search(p, 2);
    SearchResult second = search(p, 2);

    EXPECT_EQ(first.nodes, 421ULL);
    EXPECT_EQ(second.nodes, 421ULL);
    EXPECT_EQ(first.score, second.score);
}


TEST(AlphaBeta, ScoreConsistency) {
    const char* positions[] = {
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
        "4k3/8/8/3q4/8/8/8/3QK3 w - - 0 1",
        "4k3/8/8/3q4/8/8/8/3QK3 b - - 0 1",
        "6k1/5ppp/8/8/8/8/8/R3K3 w - - 0 1",
        "3r3k/8/8/3p4/8/8/8/3Q3K w - - 0 1",
        "r3k3/8/8/8/8/8/8/4K3 w - - 0 1"
    };

    for (const auto& fen : positions) {
        SCOPED_TRACE(fen);

        Position p;
        ASSERT_TRUE(p.loadFEN(fen));

        for (int depth = 0; depth <= 3; depth++) {
            SCOPED_TRACE(depth);

            EXPECT_EQ(alphaBeta(p, depth, 0),
                      negamax(p, depth, 0));

            EXPECT_EQ(searchAlphaBeta(p, depth).score,
                      search(p, depth).score);
        }
    }
}


TEST(AlphaBeta, BestMoveCorrectness) {
    const char* positions[] = {
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
        "4k3/8/8/3q4/8/8/8/3QK3 w - - 0 1",
        "4k3/8/8/3q4/8/8/8/3QK3 b - - 0 1",
        "6k1/5ppp/8/8/8/8/8/R3K3 w - - 0 1",
        "3r3k/8/8/3p4/8/8/8/3Q3K w - - 0 1"
    };

    for (const auto& fen : positions) {
        SCOPED_TRACE(fen);

        Position p;
        ASSERT_TRUE(p.loadFEN(fen));

        for (int depth = 1; depth <= 3; depth++) {
            SCOPED_TRACE(depth);

            auto legalMoves = p.generateLegalMoves();

            SearchResult result = searchAlphaBeta(p, depth);
            SearchResult reference = search(p, depth);

            ASSERT_TRUE(result.bestMove.has_value());
            ASSERT_TRUE(reference.bestMove.has_value());

            EXPECT_EQ(result.score, reference.score);

            bool found = false;

            for (const Move& move : legalMoves) {
                if (move.from == result.bestMove->from &&
                    move.to == result.bestMove->to &&
                    move.type == result.bestMove->type &&
                    move.promotion == result.bestMove->promotion) {
                    found = true;
                    break;
                }
            }

            ASSERT_TRUE(found);

            UndoState undo;
            p.makeMove(result.bestMove.value(), undo);

            int actualScore = -negamax(p, depth - 1, 1);

            p.unmakeMove(result.bestMove.value(), undo);

            EXPECT_EQ(actualScore, result.score);

            EXPECT_EQ(moveToString(result.bestMove.value()),
                      moveToString(reference.bestMove.value()));
        }
    }
}

TEST(AlphaBeta, Checkmate) {
    const char* positions[] = {
        "7k/6Q1/5K2/8/8/8/8/8 b - - 0 1",
        "8/8/8/8/8/5k2/6q1/7K w - - 0 1"
    };

    for (const auto& fen : positions) {
        Position p;
        ASSERT_TRUE(p.loadFEN(fen));

        for (int depth : {0, 3}) {
            SearchResult result = searchAlphaBeta(p, depth);

            EXPECT_EQ(result.score, -MATE_SCORE);
            EXPECT_FALSE(result.bestMove.has_value());
            EXPECT_EQ(result.nodes, 1ULL);

            EXPECT_EQ(alphaBeta(p, depth, 0), -MATE_SCORE);
        }
    }
}

TEST(AlphaBeta, Stalemate) {
    const char* positions[] = {
        "7k/5Q2/6K1/8/8/8/8/8 b - - 0 1",
        "8/8/8/8/8/6k1/5q2/7K w - - 0 1"
    };

    for (const auto& fen : positions) {
        Position p;
        ASSERT_TRUE(p.loadFEN(fen));

        for (int depth : {0, 3}) {
            SearchResult result = searchAlphaBeta(p, depth);

            EXPECT_EQ(result.score, 0);
            EXPECT_FALSE(result.bestMove.has_value());
            EXPECT_EQ(result.nodes, 1ULL);

            EXPECT_EQ(alphaBeta(p, depth, 0), 0);
        }
    }
}

TEST(AlphaBeta, DepthZero) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "4k3/8/8/8/8/8/8/3QK3 w - - 0 1"));

    SearchResult result = searchAlphaBeta(p, 0);

    EXPECT_EQ(result.score, 900);
    EXPECT_EQ(result.score, evaluate(p));
    EXPECT_FALSE(result.bestMove.has_value());
    EXPECT_EQ(result.nodes, 1ULL);
}

TEST(AlphaBeta, MateDistance) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "7k/6Q1/5K2/8/8/8/8/8 b - - 0 1"));

    EXPECT_EQ(alphaBeta(p, 0, 1), -MATE_SCORE + 1);
    EXPECT_EQ(alphaBeta(p, 0, 3), -MATE_SCORE + 3);
    EXPECT_EQ(alphaBeta(p, 0, 5), -MATE_SCORE + 5);

    EXPECT_LT(alphaBeta(p, 0, 1),
              alphaBeta(p, 0, 5));
}

TEST(AlphaBeta, MateInOne) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "6k1/5ppp/8/8/8/8/8/R3K3 w - - 0 1"));

    for (int depth = 1; depth <= 3; depth++) {
        SearchResult result = searchAlphaBeta(p, depth);

        ASSERT_TRUE(result.bestMove.has_value());
        EXPECT_EQ(result.score, MATE_SCORE - 1);
        EXPECT_EQ(moveToString(result.bestMove.value()), "a1a8");

        UndoState undo;
        p.makeMove(result.bestMove.value(), undo);

        EXPECT_TRUE(p.isCheckmate());

        p.unmakeMove(result.bestMove.value(), undo);
    }
}

TEST(AlphaBeta, PositionPreservation) {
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

        alphaBeta(p, 2, 0);
        EXPECT_EQ(p.fenSerialization(), before);

        searchAlphaBeta(p, 2);
        EXPECT_EQ(p.fenSerialization(), before);
    }
}

TEST(AlphaBeta, EqualScoreRetainsFirstMove) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"));

    auto moves = p.generateLegalMoves();
    ASSERT_FALSE(moves.empty());

    for (int depth : {1, 2}) {
        SearchResult result = searchAlphaBeta(p, depth);

        ASSERT_TRUE(result.bestMove.has_value());

        EXPECT_EQ(result.score, 0);
        EXPECT_EQ(moveToString(result.bestMove.value()),
                  moveToString(moves.front()));
    }
}

TEST(AlphaBeta, NodeCount) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"));

    EXPECT_EQ(searchAlphaBeta(p, 0).nodes, 1ULL);
    EXPECT_EQ(searchAlphaBeta(p, 1).nodes, 21ULL);
    EXPECT_EQ(searchAlphaBeta(p, 2).nodes, 60ULL);
}


TEST(AlphaBeta, NodeReduction) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"));

    for (int depth = 2; depth <= 4; depth++) {
        SCOPED_TRACE(depth);

        SearchResult plain = search(p, depth);
        SearchResult pruned = searchAlphaBeta(p, depth);

        EXPECT_EQ(plain.score, pruned.score);
        EXPECT_LT(pruned.nodes, plain.nodes);
    }
}


TEST(AlphaBeta, NodeCounterResets) {
    Position p;
    ASSERT_TRUE(p.loadFEN(
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"));

    SearchResult first = searchAlphaBeta(p, 2);

    searchAlphaBeta(p, 3);

    SearchResult second = searchAlphaBeta(p, 2);

    EXPECT_EQ(first.nodes, 60ULL);
    EXPECT_EQ(second.nodes, 60ULL);
    EXPECT_EQ(first.score, second.score);

    ASSERT_TRUE(first.bestMove.has_value());
    ASSERT_TRUE(second.bestMove.has_value());

    EXPECT_EQ(moveToString(first.bestMove.value()),
              moveToString(second.bestMove.value()));
}
