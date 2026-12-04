#include "engine_components/move_generator.hpp"
#include "engine_components/attack_tables.hpp"

#include <algorithm>

namespace {

bool kingSquareAttacked(const Position& position, u16 square, Bitmap occupied, Bitmap captured = {}) {
    const auto& enemy = position.pieceBitmaps[!position.sideToMove];
    // Looking out from the king reverses the direction of the attacking pawns.
    Bitmap attackers = (attacks::pawn(square, position.sideToMove) & enemy[Pawn])
        | (attacks::knight(square) & enemy[Knight]) | (attacks::king(square) & enemy[King])
        | (attacks::rook(square, occupied) & (enemy[Rook] | enemy[Queen]))
        | (attacks::bishop(square, occupied) & (enemy[Bishop] | enemy[Queen]));
    return (attackers & ~captured) != 0;
}

void addPawnMove(MoveList& moves, u16 from, u16 to, Move::Flags flags) {
    if(to / 8 == Rank1 || to / 8 == Rank8) {
        for(u16 promotion = Move::PromoteToKnight; promotion <= Move::PromoteToQueen; ++promotion)
            moves.emplace_back(from, to, flags | promotion);
    }
    else
        moves.emplace_back(from, to, flags);
}

void addPawnMoves(const Position& position, Bitmap enemies, MoveList& moves) {
    const Color side = position.sideToMove;
    const Bitmap occupied = position.occupancies[AllPieces];
    const u16 enPassant = position.history[position.ply].enPassant;
    const int step = side == White ? 8 : -8;
    Bitmap pawns = position.pieceBitmaps[side][Pawn];
    while(pawns) {
        u16 from = pawns.popLsb();
        if(from / 8 == (side == White ? Rank8 : Rank1))
            continue;
        auto forward = static_cast<u16>(from + step);
        if(!occupied.get(forward)) {
            addPawnMove(moves, from, forward, Move::Quiet);
            if(from / 8 == (side == White ? Rank2 : Rank7) && !occupied.get(forward + step))
                moves.emplace_back(from, forward + step, Move::DoublePush);
        }

        Bitmap diagonals = attacks::pawn(from, side);
        Bitmap captures = diagonals & enemies;
        while(captures)
            addPawnMove(moves, from, captures.popLsb(), Move::Capture);
        if(enPassant != NoSquare && diagonals.get(enPassant) && !occupied.get(enPassant)
            && position.pieceBitmaps[!side][Pawn].get(enPassant - step))
            moves.emplace_back(from, enPassant, Move::EnPassant);
    }
}

void addPieceMoves(Bitmap pieces, Bitmap destinations, Bitmap enemies, MoveList& moves, auto attacksFrom) {
    while(pieces) {
        u16 from = pieces.popLsb();
        Bitmap targets = attacksFrom(from) & destinations;
        while(targets) {
            u16 to = targets.popLsb();
            moves.emplace_back(from, to, enemies.get(to) ? Move::Capture : Move::Quiet);
        }
    }
}

bool leavesKingInCheck(const Position& position, u16 king, const Move& move) {
    const u16 from = move.getFrom();
    const u16 to = move.getTo();
    Bitmap occupied = position.occupancies[AllPieces];
    Bitmap captured;
    if(move.getFlags() & Move::Capture) {
        u16 square = to;
        if(move.getFlags() == Move::EnPassant)
            square = static_cast<u16>(to + (position.sideToMove == White ? -8 : 8));
        captured.set(square);
        occupied.pop(square);
    }
    occupied.pop(from);
    occupied.set(to);
    return kingSquareAttacked(position, from == king ? to : king, occupied, captured);
}

void addCastles(const Position& position, u16 king, MoveList& moves) {
    const bool white = position.sideToMove == White;
    if(king != (white ? e1 : e8))
        return;
    const auto& state = position.history[position.ply];
    const Bitmap occupied = position.occupancies[AllPieces];
    if(!state.castlingRights || kingSquareAttacked(position, king, occupied))
        return;

    const Bitmap rooks = position.pieceBitmaps[position.sideToMove][Rook];
    for(bool kingside : {true, false}) {
        const auto right = kingside ? (white ? UMInfo::WhiteKingside : UMInfo::BlackKingside)
                                    : (white ? UMInfo::WhiteQueenside : UMInfo::BlackQueenside);
        const auto rook = static_cast<u16>(king + (kingside ? 3 : -4));
        if(!state.getCastlingRight(right) || !rooks.get(rook))
            continue;

        const int step = kingside ? 1 : -1;
        const auto through = static_cast<u16>(king + step);
        const auto to = static_cast<u16>(through + step);
        if(occupied.get(through) || occupied.get(to) || (!kingside && occupied.get(rook + 1)))
            continue;
        Bitmap after = occupied;
        after.pop(king);
        if(kingSquareAttacked(position, through, after))
            continue;
        after.pop(rook);
        after.set(through);
        if(!kingSquareAttacked(position, to, after))
            moves.emplace_back(king, to, kingside ? Move::KingsideCastle : Move::QueensideCastle);
    }
}

}

bool MoveGenerator::inCheck(const Position& position) const {
    const u16 king = position.pieceBitmaps[position.sideToMove][King].lsb();
    return kingSquareAttacked(position, king, position.occupancies[AllPieces]);
}

MoveList MoveGenerator::generateMoves(const Position& position) const {
    const auto& pieces = position.pieceBitmaps[position.sideToMove];
    const Bitmap occupied = position.occupancies[AllPieces];
    const auto opponent = !position.sideToMove;
    const Bitmap enemies = position.occupancies[opponent] & ~position.pieceBitmaps[opponent][King];
    const Bitmap destinations = ~occupied | enemies;
    MoveList moves;
    addPawnMoves(position, enemies, moves);
    addPieceMoves(pieces[Knight], destinations, enemies, moves, attacks::knight);
    addPieceMoves(pieces[Bishop], destinations, enemies, moves, [&](u16 sq) { return attacks::bishop(sq, occupied); });
    addPieceMoves(pieces[Rook], destinations, enemies, moves, [&](u16 sq) { return attacks::rook(sq, occupied); });
    addPieceMoves(pieces[Queen], destinations, enemies, moves, [&](u16 sq) { return attacks::queen(sq, occupied); });
    addPieceMoves(pieces[King], destinations, enemies, moves, attacks::king);

    const u16 king = pieces[King].lsb();
    std::erase_if(moves, [&](const Move& move) { return leavesKingInCheck(position, king, move); });
    addCastles(position, king, moves);
    return moves;
}
