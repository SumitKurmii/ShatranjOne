#include "position.h"
#include <sstream>
#include <charconv>
#include"move.h"
using namespace std;
Position::Position() {
    for (int i = 0; i < 64; i++) {
        board[i] = 0;
    }

    sideToMove = WHITE;
    castlingRights.reset();
    enPassantTargetSquare = -1;
    halfMoveClock = 0;
    fullMoveNumber = 1;
}

void Position::setBoard(int square, int pieceCode) {
    if (square < 0 || square >= 64) {
        return;
    }

    switch (pieceCode) {
        case EMPTY:
        case WP:
        case WK:
        case WQ:
        case WB:
        case WN:
        case WR:
        case BP:
        case BK:
        case BQ:
        case BB:
        case BN:
        case BR:
            board[square] = pieceCode;
            break;

        default:
            return;
    }
}

int Position::viewBoard(int square) const {
    if (square >= 0 && square < 64) {
        return board[square];
    }

    return -1;
}

void Position::printBoard() {
    for (int i = 0; i < 64; i++) {
        std::cout << board[i] << " ";

        if ((i + 1) % 8 == 0) {
            std::cout << std::endl;
        }
    }
}


void Position::setSideToMove(Color color) {
    if (color == WHITE || color == BLACK) {
        sideToMove = color;
    }
}
Color Position::getSideToMove() const {
    return sideToMove;
}


void Position::setCastlingRights(bool K, bool Q, bool k, bool q) {
    castlingRights[0] = K;
    castlingRights[1] = Q;
    castlingRights[2] = k;
    castlingRights[3] = q;
}

bool Position::getCastlingRights(int index) const {
    if (index < 0 || index >= 4) {
        return false;
    }

    return castlingRights[index];
}

void Position::setEnPassantTargetSquare(int square) {
    if (square >= 0 && square < 64) {
        enPassantTargetSquare = square;
    } else {
        enPassantTargetSquare = -1;
    }
}

int Position::getEnPassantTargetSquare() const {
    return enPassantTargetSquare;
}

void Position::setHalfMoveClock(int count) {
    halfMoveClock = count;
}

int Position::getHalfMoveClock() const {
    return halfMoveClock;
}

void Position::setFullMoveNumber(int count) {
    fullMoveNumber = count;
}

int Position::getFullMoveNumber() const {
    return fullMoveNumber;
}

void Position::printPosition() {
    std::cout << "Board: " << std::endl;
    printBoard();

    std::cout << "Side to move: "
              << (sideToMove == WHITE ? "White" : "Black")
              << std::endl;

    std::cout << "Castling rights: "
              << castlingRights
              << std::endl;

    std::cout << "En-passant target square: "
              << enPassantTargetSquare
              << std::endl;

    std::cout << "Half-move clock: "
              << halfMoveClock
              << std::endl;

    std::cout << "Full-move number: "
              << fullMoveNumber
              << std::endl;
}

void Position::resetPosition() {
    for (int i = 0; i < 64; i++) {
        board[i] = 0;
    }

    sideToMove = WHITE;
    castlingRights.reset();
    enPassantTargetSquare = -1;
    halfMoveClock = 0;
    fullMoveNumber = 1;
}

int Position::getPieceCode(int square) const {
    return viewBoard(square);
}


// fen parsing function 
bool Position::loadFEN(const std::string& fen) {
    Position parsed;
    std::stringstream ss(fen);

    std::string boardPart;
    std::string sidePart;
    std::string castlingPart;
    std::string enPassantPart;
    std::string halfMoveStr;
    std::string fullMoveStr;

    // Extract exactly six whitespace-separated fields.
    if (!(ss >> boardPart >> sidePart >> castlingPart
             >> enPassantPart >> halfMoveStr >> fullMoveStr)) {
        return false;
    }

    std::string extraField;
    if (ss >> extraField) {
        return false;
    }

    // Strict numeric field parsing.
    int halfMovePart;
    int fullMovePart;

    auto parseCounter = [](const std::string& str, int& value) {
        if (str.empty()) return false;

        for (char c : str) {
            if (c < '0' || c > '9') return false;
        }

        auto result = std::from_chars(
            str.data(), str.data() + str.size(), value
        );

        return result.ec == std::errc{} &&
               result.ptr == str.data() + str.size();
    };

    if (!parseCounter(halfMoveStr, halfMovePart) ||
        !parseCounter(fullMoveStr, fullMovePart)) {
        return false;
    }

    // 1. Parse board placement.
    int rank = 7;
    int file = 0;

    for (char c : boardPart) {
        if (c == '/') {
            if (file != 8 || rank == 0) {
                return false;
            }

            --rank;
            file = 0;
        }
        else if (c >= '1' && c <= '8') {
            int emptySquares = c - '0';

            if (file + emptySquares > 8) {
                return false;
            }

            file += emptySquares;
        }
        else {
            int pieceCode = EMPTY;

            switch (c) {
                case 'P': pieceCode = WP; break;
                case 'K': pieceCode = WK; break;
                case 'Q': pieceCode = WQ; break;
                case 'B': pieceCode = WB; break;
                case 'N': pieceCode = WN; break;
                case 'R': pieceCode = WR; break;

                case 'p': pieceCode = BP; break;
                case 'k': pieceCode = BK; break;
                case 'q': pieceCode = BQ; break;
                case 'b': pieceCode = BB; break;
                case 'n': pieceCode = BN; break;
                case 'r': pieceCode = BR; break;

                default:
                    return false;
            }

            if (rank < 0 || file >= 8) {
                return false;
            }

            parsed.setBoard(rank * 8 + file, pieceCode);
            ++file;
        }
    }

    if (rank != 0 || file != 8) {
        return false;
    }

    // 2. Validate exactly one king of each colour.
    int whiteKingCount = 0;
    int blackKingCount = 0;

    for (int square = 0; square < 64; ++square) {
        int piece = parsed.getPieceCode(square);

        if (piece == WK) {
            ++whiteKingCount;
        }
        else if (piece == BK) {
            ++blackKingCount;
        }

        // Pawns cannot occupy rank 1 or rank 8.
        if ((piece == WP || piece == BP) &&
            (square / 8 == 0 || square / 8 == 7)) {
            return false;
        }
    }

    if (whiteKingCount != 1 || blackKingCount != 1) {
        return false;
    }

    // 3. Side to move.
    if (sidePart == "w") {
        parsed.setSideToMove(WHITE);
    }
    else if (sidePart == "b") {
        parsed.setSideToMove(BLACK);
    }
    else {
        return false;
    }

    // 4. Castling rights.
    bool K = false;
    bool Q = false;
    bool k = false;
    bool q = false;

    if (castlingPart != "-") {
        for (char c : castlingPart) {
            switch (c) {
                case 'K':
                    if (K) return false;
                    K = true;
                    break;

                case 'Q':
                    if (Q) return false;
                    Q = true;
                    break;

                case 'k':
                    if (k) return false;
                    k = true;
                    break;

                case 'q':
                    if (q) return false;
                    q = true;
                    break;

                default:
                    return false;
            }
        }
    }

    // Required king and rook locations for each right.
    if (K && (parsed.getPieceCode(E1) != WK ||
              parsed.getPieceCode(H1) != WR)) {
        return false;
    }

    if (Q && (parsed.getPieceCode(E1) != WK ||
              parsed.getPieceCode(A1) != WR)) {
        return false;
    }

    if (k && (parsed.getPieceCode(E8) != BK ||
              parsed.getPieceCode(H8) != BR)) {
        return false;
    }

    if (q && (parsed.getPieceCode(E8) != BK ||
              parsed.getPieceCode(A8) != BR)) {
        return false;
    }

    parsed.setCastlingRights(K, Q, k, q);

    // 5. En-passant validation.
    if (enPassantPart == "-") {
        parsed.setEnPassantTargetSquare(-1);
    }
    else {
        if (enPassantPart.length() != 2) {
            return false;
        }

        int epFile = enPassantPart[0] - 'a';
        int epRank = enPassantPart[1] - '1';

        if (epFile < 0 || epFile > 7) {
            return false;
        }

        int epSquare = epRank * 8 + epFile;

        if (parsed.getSideToMove() == WHITE) {
            // Black must just have moved a pawn from rank 7 to rank 5.
            if (epRank != 5 ||
                parsed.getPieceCode(epSquare) != EMPTY ||
                parsed.getPieceCode(epSquare - 8) != BP ||
                parsed.getPieceCode(epSquare + 8) != EMPTY) {
                return false;
            }
        }
        else {
            // White must just have moved a pawn from rank 2 to rank 4.
            if (epRank != 2 ||
                parsed.getPieceCode(epSquare) != EMPTY ||
                parsed.getPieceCode(epSquare + 8) != WP ||
                parsed.getPieceCode(epSquare - 8) != EMPTY) {
                return false;
            }
        }

        // A double pawn push resets the halfmove clock.
        if (halfMovePart != 0) {
            return false;
        }

        parsed.setEnPassantTargetSquare(epSquare);
    }

    // 6. Move counters.
    if (halfMovePart < 0 || fullMovePart < 1) {
        return false;
    }

    parsed.setHalfMoveClock(halfMovePart);
    parsed.setFullMoveNumber(fullMovePart);

    *this = parsed;
    return true;
}
//fen Serialization
std::string Position::fenSerialization() const {
    std::string s;
    // 1. Piece placement
    for (int rank = 7; rank >= 0; rank--) {

        int emptyCount = 0;

        for (int file = 0; file < 8; file++) {

            int sq = rank * 8 + file;
            int pieceCode = getPieceCode(sq);

            if (pieceCode == EMPTY) {
                emptyCount++;
            }
            else {

                if (emptyCount > 0) {
                    s += std::to_string(emptyCount);
                    emptyCount = 0;
                }

                switch (pieceCode) {

                    case WP: s += 'P'; break;
                    case WK: s += 'K'; break;
                    case WQ: s += 'Q'; break;
                    case WB: s += 'B'; break;
                    case WN: s += 'N'; break;
                    case WR: s += 'R'; break;

                    case BP: s += 'p'; break;
                    case BK: s += 'k'; break;
                    case BQ: s += 'q'; break;
                    case BB: s += 'b'; break;
                    case BN: s += 'n'; break;
                    case BR: s += 'r'; break;

                    default:
                        throw std::logic_error(
                            "Invalid piece code in board"
                        );
                }
            }
        }

        // Flush remaining empty squares
        if (emptyCount > 0) {
            s += std::to_string(emptyCount);
        }

        if (rank > 0) {
            s += '/';
        }
    }

    // 2. Side to move
    s += ' ';
    s += (getSideToMove() == WHITE ? 'w' : 'b');

    // 3. Castling rights
    s += ' ';

    bool hasCastlingRights = false;

    if (getCastlingRights(0)) {
        s += 'K';
        hasCastlingRights = true;
    }

    if (getCastlingRights(1)) {
        s += 'Q';
        hasCastlingRights = true;
    }

    if (getCastlingRights(2)) {
        s += 'k';
        hasCastlingRights = true;
    }

    if (getCastlingRights(3)) {
        s += 'q';
        hasCastlingRights = true;
    }

    if (!hasCastlingRights) {
        s += '-';
    }

    // 4. En-passant target square
    s += ' ';

    int epSquare = getEnPassantTargetSquare();

    if (epSquare == -1) {
        s += '-';
    }
    else if (epSquare >= 0 && epSquare < 64) {
        char fileChar = 'a' + (epSquare % 8);
        char rankChar = '1' + (epSquare / 8);

        s += fileChar;
        s += rankChar;
    }
    else {
        throw std::logic_error("Invalid en-passant square");
    }

    // 5. Halfmove clock
    s += ' ';
    s += std::to_string(getHalfMoveClock());

    // 6. Fullmove number
    s += ' ';
    s += std::to_string(getFullMoveNumber());

    return s;
}



//Move GENRATION
// attacked or in check functions
//check if a square is attacked by a specific color

bool Position::isSquareAttacked(int square, Color byColor) const {
    if (square < 0 || square >= 64) {
        return false;
    }

    int r = square / 8;
    int f = square % 8;

    auto valid=[](int r, int f) {
        return r >= 0 && r < 8 && f >= 0 && f < 8;
    };
    int sign = (byColor == WHITE) ? 1 : -1;
    int potentialRank = r - sign;
    if (byColor != WHITE && byColor != BLACK)
    return false;
   for (int deltaf : {-1, 1}) {
        int potentialFile = f + deltaf;

        if (valid(potentialRank, potentialFile) &&
            board[potentialRank * 8 + potentialFile] == sign * WP)
            return true;
    }
    constexpr int knightOffsets[8][2] = {
    {2, 1}, {2, -1},
    {-2, 1}, {-2, -1},
    {1, 2}, {1, -2},
    {-1, 2}, {-1, -2}
};

for (const auto& offset : knightOffsets) {
    int nr = r + offset[0];
    int nf = f + offset[1];

    if (valid(nr, nf) &&
        board[nr * 8 + nf] == sign * WN)
        return true;
}
constexpr int directions[8][2] = {
    {1, 0}, {-1, 0},
    {0, 1}, {0, -1},
    {1, 1}, {1, -1},
    {-1, 1}, {-1, -1}
};
for (const auto& dir : directions) {
    int dr = dir[0];
    int df = dir[1];

    int nr = r + dr;
    int nf = f + df;

    bool diagonal = dr != 0 && df != 0;
    int distance = 1;

    while (valid(nr, nf)) {
        int piece = board[nr * 8 + nf];

        if (piece != EMPTY) {
            if (piece == sign * WQ ||
                piece == sign * (diagonal ? WB : WR) ||
                (distance == 1 && piece == sign * WK))
                return true;

            break;
        }

        nr += dr;
        nf += df;
        distance++;
    }}
return false;
}

// Find the square of the king of the specified color
int Position::findKing(Color color) const {
    if (color != WHITE && color != BLACK)
        return NO_SQUARE;

    int kingCode = (color == WHITE) ? WK : BK;

    for (int sq = 0; sq < 64; sq++) {
        if (board[sq] == kingCode)
            return sq;
    }

    return NO_SQUARE;
}
// Check if the king of the specified color is in check
bool Position::isInCheck(Color color) const {
    int kingSquare = findKing(color);
    if (kingSquare == NO_SQUARE)
        return false;
    return isSquareAttacked(kingSquare, (color == WHITE) ? BLACK : WHITE);
}



// **Make a move on the board and update the position state**

void Position::makeMove(const Move& move, UndoState& undo) {
    int from = move.from;
    int to = move.to;

    int movingPiece = board[from];
// Save the current state for undo
    undo.capturedPiece = board[to];
    undo.castlingRights = castlingRights;
    undo.enPassantTargetSquare = enPassantTargetSquare;
    undo.halfMoveClock = halfMoveClock;
    undo.fullMoveNumber = fullMoveNumber;
// Handle en-passant capture
    if (move.type == EN_PASSANT) {
    int capturedSquare = to +
        ((sideToMove == WHITE) ? -8 : 8);

    undo.capturedPiece = board[capturedSquare];
    board[capturedSquare] = EMPTY;
   }
// Move the piece and handle promotion
    board[to] = (move.type == PROMOTION)
               ? move.promotion
               : movingPiece;

    board[from] = EMPTY;
    // Handle castling
    if (move.type == CASTLING) {
    int rookFrom;
    int rookTo;

    if (to > from) {
        rookFrom = from + 3;
        rookTo = from + 1;
    } else {
        rookFrom = from - 4;
        rookTo = from - 1;
    }

    board[rookTo] = board[rookFrom];
    board[rookFrom] = EMPTY;
}
// Reset half-move clock if a pawn moved or a piece was captured

    if(movingPiece == WP || movingPiece == BP || undo.capturedPiece != EMPTY) {
        halfMoveClock = 0;
    } else {
        halfMoveClock++;
    }
    if (sideToMove == BLACK) {
        fullMoveNumber++;
    }

// Handle special moves
    enPassantTargetSquare = NO_SQUARE;

    if (move.type == DOUBLE_PAWN_PUSH) {
    enPassantTargetSquare = (from + to) / 2;
    }
      

// Update side to move
    sideToMove = (sideToMove == WHITE) ? BLACK : WHITE;

    // Update castling rights based on the move
    if (movingPiece == WK) {
    castlingRights[0] = false;
    castlingRights[1] = false;
     }
     else if (movingPiece == BK) {
    castlingRights[2] = false;
    castlingRights[3] = false;
    }
    else if (movingPiece == WR) {
        if (from == H1) {
            castlingRights[0] = false;
        } else if (from == A1) {
            castlingRights[1] = false;
        }
    }
    else if (movingPiece == BR) {
        if (from == H8) {
            castlingRights[2] = false;
        } else if (from == A8) {
            castlingRights[3] = false;
        }
    }
    if (undo.capturedPiece == WR) {
    if (to == H1)
        castlingRights[0] = false;
    else if (to == A1)
        castlingRights[1] = false;
    }
    else if (undo.capturedPiece == BR) {
    if (to == H8)
        castlingRights[2] = false;
    else if (to == A8)
        castlingRights[3] = false;
     }
}

//**unmakeMove - Reverts a move and restores the previous board state */

void Position::unmakeMove(const Move& move, const UndoState& undo) {
    int from = move.from;
    int to = move.to;

    sideToMove = (sideToMove == WHITE) ? BLACK : WHITE;
    // Restore the board state
    
    board[from] = (move.type == PROMOTION)
                ? ((sideToMove == WHITE) ? WP : BP)
                : board[to];
  if(move.type == EN_PASSANT){
    int capturedSquare= to + ((sideToMove ==WHITE)? -8:8);
    board[capturedSquare]=undo.capturedPiece;
    board[to]=EMPTY;
  }else{
    board[to] = undo.capturedPiece;
  }
  if (move.type == CASTLING) {
    int rookFrom = (to > from) ? from + 3 : from - 4;
    int rookTo = (to > from) ? from + 1 : from - 1;

    board[rookFrom] = board[rookTo];
    board[rookTo] = EMPTY;
}
    // restore metadata
    castlingRights = undo.castlingRights;
    enPassantTargetSquare = undo.enPassantTargetSquare;
    halfMoveClock = undo.halfMoveClock;
    fullMoveNumber = undo.fullMoveNumber;

    
}

//PseudoLegalMOVE GENRATION 
std::vector<Move> Position::generatePseudoLegalMoves() const {
    std::vector<Move> moves;

    int sign = (sideToMove == WHITE) ? 1 : -1;

    for (int sq = 0; sq < 64; sq++) {
        int piece = board[sq] * sign;

        if (piece <= 0)
            continue;

        switch (piece) {
            case WP:
                generatePawnMoves(sq, moves);
                break;

            case WN:
                generateKnightMoves(sq, moves);
                break;

            case WB:
            case WR:
            case WQ:
                generateSlidingMoves(sq, moves);
                break;

            case WK:
                generateKingMoves(sq, moves);
                break;
        }
    }

    return moves;
}

//Private function to generate knight moves

void Position::generateKnightMoves(int square, std::vector<Move>& moves) const {


    constexpr int offsets[8][2] = {
        {2, 1}, {2, -1},
        {-2, 1}, {-2, -1},
        {1, 2}, {1, -2},
        {-1, 2}, {-1, -2}
    };

    int r = square / 8;
    int f = square % 8;

    int sign = (sideToMove == WHITE) ? 1 : -1;

    for (const auto& offset : offsets) {
        int nr = r + offset[0];
        int nf = f + offset[1];

        if (nr < 0 || nr >= 8 || nf < 0 || nf >= 8)
            continue;

        int to = nr * 8 + nf;
        int target = board[to] * sign;

        if (target <= 0 && target != BK)
            moves.push_back({square, to});
    }
}

//Private function to generate sliding moves (bishop, rook, queen)
void Position::generateSlidingMoves(int square, std::vector<Move>& moves) const {

    constexpr int directions[8][2] = {
        {1, 0}, {-1, 0},
        {0, 1}, {0, -1},
        {1, 1}, {1, -1},
        {-1, 1}, {-1, -1}
    };

    int r = square / 8;
    int f = square % 8;

    int sign = (sideToMove == WHITE) ? 1 : -1;
    int piece = board[square] * sign;

    for (const auto& dir : directions) {
        int dr = dir[0];
        int df = dir[1];

        bool diagonal = dr != 0 && df != 0;

        if (piece == WR && diagonal)
            continue;

        if (piece == WB && !diagonal)
            continue;

        int nr = r + dr;
        int nf = f + df;

        while (nr >= 0 && nr < 8 &&
               nf >= 0 && nf < 8) {

            int to = nr * 8 + nf;
            int target = board[to] * sign;

            if (target > 0 || target == BK)
                break;

            moves.push_back({square, to});

            if (target < 0)
                break;

            nr += dr;
            nf += df;

        }
    }
  
    
}

// Private function to generate king moves
void Position::generateKingMoves(int square, std::vector<Move>& moves) const {

    int r = square / 8;
    int f = square % 8;

    int sign = (sideToMove == WHITE) ? 1 : -1;

    for (int dr = -1; dr <= 1; dr++) {
        for (int df = -1; df <= 1; df++) {

            if (dr == 0 && df == 0)
                continue;

            int nr = r + dr;
            int nf = f + df;

            if (nr < 0 || nr >= 8 ||
                nf < 0 || nf >= 8)
                continue;

            int to = nr * 8 + nf;
            int target = board[to] * sign;

            if (target <= 0 && target != BK)
                moves.push_back({square, to});
        }
    }

    // Castling moves
int home = (sideToMove == WHITE) ? E1 : E8;
int rights = (sideToMove == WHITE) ? 0 : 2;

Color enemy = (sideToMove == WHITE) ? BLACK : WHITE;

if (square != home || isSquareAttacked(home, enemy))
    return;

// Kingside castling
if (castlingRights[rights] &&
    board[home + 3] == sign * WR &&
    board[home + 1] == EMPTY &&
    board[home + 2] == EMPTY &&
    !isSquareAttacked(home + 1, enemy) &&
    !isSquareAttacked(home + 2, enemy)) {

    moves.push_back({home, home + 2, CASTLING});
}

// Queenside castling
if (castlingRights[rights + 1] &&
    board[home - 4] == sign * WR &&
    board[home - 1] == EMPTY &&
    board[home - 2] == EMPTY &&
    board[home - 3] == EMPTY &&
    !isSquareAttacked(home - 1, enemy) &&
    !isSquareAttacked(home - 2, enemy)) {

    moves.push_back({home, home - 2, CASTLING});
}
}

//Private function to generate pawn moves
void Position::generatePawnMoves( int square, std::vector<Move>& moves) const {

    int r = square / 8;
    int f = square % 8;

    int sign = (sideToMove == WHITE) ? 1 : -1;
    int startRank = (sideToMove == WHITE) ? 1 : 6;
    int promotionRank = (sideToMove == WHITE) ? 7 : 0;

    int nr = r + sign;

    if (nr < 0 || nr >= 8)
        return;

    // Add normal or promotion moves
    auto addMove = [&](int to) {
        if (nr == promotionRank) {
            for (int piece : {WQ, WR, WB, WN}) {
                moves.push_back({
                    square, to, PROMOTION, sign * piece
                });
            }
        } else {
            moves.push_back({square, to});
        }
    };

    // Single and double pawn pushes
    int to = nr * 8 + f;

    if (board[to] == EMPTY) {
        addMove(to);

        if (r == startRank) {
            int doubleTo = (r + 2 * sign) * 8 + f;

            if (board[doubleTo] == EMPTY)
                moves.push_back({
                    square, doubleTo, DOUBLE_PAWN_PUSH
                });
        }
    }

    // Diagonal captures and en passant
    for (int df : {-1, 1}) {
        int nf = f + df;

        if (nf < 0 || nf >= 8)
            continue;

        int to = nr * 8 + nf;
        int target = board[to] * sign;

        if (target < 0 && target != BK) {
            addMove(to);
        }
        else if (target == EMPTY &&
                 to == enPassantTargetSquare &&
                 r == (sideToMove == WHITE ? 4 : 3) &&
                 board[to - sign * 8] == -sign * WP) {

            moves.push_back({square, to, EN_PASSANT});
        }
    }
}

//** Generate legal moves by filtering pseudo-legal moves */
std::vector<Move> Position::generateLegalMoves() {
    vector<Move> pseudoMoves = generatePseudoLegalMoves();
    vector<Move> legalMoves;
    const Color PreviousSideToMove = sideToMove;
    for(const Move& move : pseudoMoves){
        UndoState undo;
        makeMove(move,undo);
        if(!isInCheck(PreviousSideToMove)){
            legalMoves.push_back(move);
        }
        unmakeMove(move,undo);
    }
    return legalMoves;
}

bool Position::isCheckmate() {
    return isInCheck(sideToMove) &&
           generateLegalMoves().empty();
}

bool Position::isStalemate() {
    return !isInCheck(sideToMove) &&
           generateLegalMoves().empty();
}

bool Position::tryMakeMove(const std::string& moveStr, UndoState& undo) {
    if (moveStr.length() < 4 || moveStr.length() > 5) {
        return false;
    }
    auto legalMoves = generateLegalMoves();
    for (const auto& move : legalMoves) {
        if (moveToString(move) == moveStr) {
            makeMove(move, undo);
            return true;
        }
    }
    return false;}