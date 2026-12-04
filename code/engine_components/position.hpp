#pragma once

#include "engine_components/primitives/bitmap.hpp"
#include "engine_components/primitives/move.hpp"

#include <array>
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

struct UMInfo {
    bool operator==(const UMInfo&) const = default;
    void setCastlingRight(char right) { castlingRights |= (1 << right); }
    void popCastlingRight(char right) { castlingRights &= ~(1 << right); }
    bool getCastlingRight(char right) const { return static_cast<bool>(castlingRights & (1 << right)); }

    enum : char { WhiteKingside, WhiteQueenside, BlackKingside, BlackQueenside };
    u64 previousHalfmoveClock = 0;
    Move move;
    u16 enPassant = NoSquare;
    char castlingRights = 0;
    char capturedPiece = NoSquare; // Encoded mailbox value.
};

struct Position {
    Position(std::string fenString = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");

    // Precondition: move is a legal, fully flagged move for this position.
    void makeMove(Move move);
    // Undo the latest move. Throws std::logic_error at the loaded FEN.
    void undoMove();

    std::array<std::array<Bitmap, PieceCount>, ColorCount> pieceBitmaps;
    std::array<Bitmap, ColorCount + 1> occupancies; // AllPieces includes both sides.
    std::array<char, SquareCount> mailbox;
    Color sideToMove;
    u64 halfmoveClock;
    u64 fullmoveNumber;
    std::size_t ply = 0; // Local undo depth starts at the loaded position.
    std::vector<UMInfo> history;

private:
    void initPieces(std::string_view placement);
    void placePiece(Color side, Piece piece, u16 square);
    void removePiece(Color side, Piece piece, u16 square);
    void moveCastlingRook(Color side, Move move, bool undo);
};
