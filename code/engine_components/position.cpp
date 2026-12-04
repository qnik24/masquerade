#include "engine_components/position.hpp"

#include <charconv>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {

u64 parseCounter(std::string_view field) {
    u64 value;
    const char* end = field.data() + field.size();
    auto [next, error] = std::from_chars(field.data(), end, value);
    if(error != std::errc{} || next != end)
        throw std::invalid_argument("Invalid FEN move counter");
    return value;
}

void parseCastling(std::string_view field, UMInfo& state) {
    if(field == "-")
        return;

    constexpr std::string_view rights = "KQkq";
    for(char symbol : field) {
        auto index = rights.find(symbol);
        if(index == rights.npos)
            throw std::invalid_argument("Unknown FEN castling right");
        auto right = static_cast<char>(index);
        if(state.getCastlingRight(right))
            throw std::invalid_argument("Duplicate FEN castling right");
        state.setCastlingRight(right);
    }
}

u16 parseEnPassant(std::string_view field, Color side) {
    if(field == "-")
        return NoSquare;
    if(field.size() != 2 || field[0] < 'a' || field[0] > 'h' || field[1] != (side == White ? '6' : '3'))
        throw std::invalid_argument("Invalid FEN en passant target");
    return static_cast<u16>((field[1] - '1') * 8 + (field[0] - 'a'));
}

Piece pieceType(char occupant) {
    return static_cast<Piece>(occupant & 7);
}

u16 captureSquare(Move move, Color mover) {
    if(move.getFlags() == Move::EnPassant)
        return static_cast<u16>(move.getTo() + (mover == White ? -8 : 8));
    return move.getTo();
}

void clearRookRight(UMInfo& state, Color side, u16 square) {
    if(square == (side == White ? h1 : h8))
        state.popCastlingRight(side == White ? UMInfo::WhiteKingside : UMInfo::BlackKingside);
    else if(square == (side == White ? a1 : a8))
        state.popCastlingRight(side == White ? UMInfo::WhiteQueenside : UMInfo::BlackQueenside);
}

}

void Position::placePiece(Color side, Piece piece, u16 square) {
    pieceBitmaps[side][piece].set(square);
    occupancies[side].set(square);
    occupancies[AllPieces].set(square);
    mailbox[square] = static_cast<char>((8 * side) | piece);
}

void Position::removePiece(Color side, Piece piece, u16 square) {
    pieceBitmaps[side][piece].pop(square);
    occupancies[side].pop(square);
    occupancies[AllPieces].pop(square);
    mailbox[square] = NoSquare;
}

void Position::initPieces(std::string_view placement) {
    constexpr std::string_view pieces = "pnbrqkPNBRQK";
    int rank = Rank8;
    int file = FileA;
    bool previousWasDigit = false;
    mailbox.fill(NoSquare);

    for(char symbol : placement) {
        if(symbol == '/') {
            if(file != FileCount || rank == Rank1)
                throw std::invalid_argument("Invalid FEN rank separator");
            --rank;
            file = FileA;
            previousWasDigit = false;
        }
        else if(symbol >= '1' && symbol <= '8') {
            file += symbol - '0';
            if(previousWasDigit || file > FileCount)
                throw std::invalid_argument("Invalid FEN empty-square run");
            previousWasDigit = true;
        }
        else {
            auto index = pieces.find(symbol);
            if(index == pieces.npos || file >= FileCount)
                throw std::invalid_argument("Invalid FEN piece placement");

            auto square = static_cast<u16>(rank * 8 + file);
            Color color = index < PieceCount ? Black : White;
            auto piece = static_cast<Piece>(index % PieceCount);
            placePiece(color, piece, square);
            ++file;
            previousWasDigit = false;
        }
    }

    if(rank != Rank1 || file != FileCount)
        throw std::invalid_argument("FEN must contain eight ranks of eight squares");
    if(pieceBitmaps[White][King].count() != 1 || pieceBitmaps[Black][King].count() != 1)
        throw std::invalid_argument("FEN must contain one king of each color");
}

Position::Position(std::string fenString) : history(1) {
    std::istringstream input(std::move(fenString));
    std::string placement, side, castling, enPassant, halfmove, fullmove, extra;
    if(!(input >> placement >> side >> castling >> enPassant >> halfmove >> fullmove) || input >> extra)
        throw std::invalid_argument("FEN must contain six fields");

    if(side == "w")
        sideToMove = White;
    else if(side == "b")
        sideToMove = Black;
    else
        throw std::invalid_argument("Invalid FEN side to move");

    halfmoveClock = parseCounter(halfmove);
    fullmoveNumber = parseCounter(fullmove);
    if(fullmoveNumber == 0)
        throw std::invalid_argument("FEN fullmove number must be positive");
    parseCastling(castling, history[0]);
    history[0].enPassant = parseEnPassant(enPassant, sideToMove);
    initPieces(placement);
}

void Position::moveCastlingRook(Color side, Move move, bool undo) {
    const u16 flags = move.getFlags();
    if(flags != Move::KingsideCastle && flags != Move::QueensideCastle)
        return;

    const bool kingside = flags == Move::KingsideCastle;
    u16 from = static_cast<u16>(move.getFrom() + (kingside ? 3 : -4));
    u16 to = static_cast<u16>(move.getFrom() + (kingside ? 1 : -1));
    if(undo)
        std::swap(from, to);
    removePiece(side, Rook, from);
    placePiece(side, Rook, to);
}

void Position::makeMove(Move move) {
    const u16 from = move.getFrom();
    const u16 to = move.getTo();
    const u16 flags = move.getFlags();
    const Color mover = sideToMove;
    const Color opponent = mover == White ? Black : White;
    const Piece piece = pieceType(mailbox[from]);
    const bool resetsClock = piece == Pawn || (flags & Move::Capture);
    if(!resetsClock && halfmoveClock == std::numeric_limits<u64>::max())
        throw std::overflow_error("Halfmove clock overflow");
    if(mover == Black && fullmoveNumber == std::numeric_limits<u64>::max())
        throw std::overflow_error("Fullmove number overflow");

    UMInfo next;
    next.move = move;
    next.previousHalfmoveClock = halfmoveClock;
    next.castlingRights = history.back().castlingRights;
    if(flags == Move::DoublePush)
        next.enPassant = static_cast<u16>((from + to) / 2);
    if(piece == King) {
        next.popCastlingRight(mover == White ? UMInfo::WhiteKingside : UMInfo::BlackKingside);
        next.popCastlingRight(mover == White ? UMInfo::WhiteQueenside : UMInfo::BlackQueenside);
    }
    else if(piece == Rook)
        clearRookRight(next, mover, from);

    const u16 capturedAt = captureSquare(move, mover);
    if(flags & Move::Capture) {
        next.capturedPiece = mailbox[capturedAt];
        if(pieceType(next.capturedPiece) == Rook)
            clearRookRight(next, opponent, capturedAt);
    }
    history.push_back(next);

    if(next.capturedPiece != NoSquare)
        removePiece(opponent, pieceType(next.capturedPiece), capturedAt);
    removePiece(mover, piece, from);
    const Piece arriving = (flags & Move::PromoteToKnight) ? static_cast<Piece>(Knight + (flags & 3)) : piece;
    placePiece(mover, arriving, to);
    moveCastlingRook(mover, move, false);

    halfmoveClock = resetsClock ? 0 : halfmoveClock + 1;
    if(mover == Black)
        ++fullmoveNumber;
    sideToMove = opponent;
    ++ply;
}

void Position::undoMove() {
    if(ply == 0)
        throw std::logic_error("Cannot undo past the loaded position");

    const UMInfo& state = history.back();
    const Move move = state.move;
    const Color opponent = sideToMove;
    const Color mover = opponent == White ? Black : White;
    const Piece arriving = pieceType(mailbox[move.getTo()]);
    removePiece(mover, arriving, move.getTo());
    placePiece(mover, (move.getFlags() & Move::PromoteToKnight) ? Pawn : arriving, move.getFrom());
    moveCastlingRook(mover, move, true);
    if(state.capturedPiece != NoSquare)
        placePiece(opponent, pieceType(state.capturedPiece), captureSquare(move, mover));

    halfmoveClock = state.previousHalfmoveClock;
    if(mover == Black)
        --fullmoveNumber;
    sideToMove = mover;
    history.pop_back();
    --ply;
}
