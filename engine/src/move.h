#ifndef MOVE_H
#define MOVE_H
#include <bitset>

enum MoveType {
    NORMAL,
    DOUBLE_PAWN_PUSH,
    CASTLING,
    EN_PASSANT,
    PROMOTION
};

struct Move {
    int from;
    int to;
    MoveType type = NORMAL;
    int promotion =0; 

};

struct UndoState {
    int capturedPiece;
    std::bitset<4> castlingRights;
    int enPassantTargetSquare;
    int halfMoveClock;
    int fullMoveNumber;
};
#endif 