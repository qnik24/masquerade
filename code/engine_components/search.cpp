#include "engine_components/search.hpp"
#include "engine_components/move_generator.hpp"

#include <algorithm>
#include <array>
#include <limits>
#include <stdexcept>

namespace {

constexpr int kInfinity = std::numeric_limits<int>::max();
constexpr int kMateScore = 100000;

int evaluateMaterial(const Position& position) {
    constexpr std::array<int, PieceCount> values{100, 320, 330, 500, 900, 0};
    int score = 0;
    for(int piece = Pawn; piece < King; ++piece) {
        int balance = position.pieceBitmaps[White][piece].count() - position.pieceBitmaps[Black][piece].count();
        score += values[piece] * balance;
    }
    return position.sideToMove == White ? score : -score;
}

struct SearchResult {
    int score;
    std::optional<Move> move;
};

SearchResult negamax(Position& position, int depth, int alpha, int beta) {
    const MoveGenerator generator;
    const auto moves = generator.generateMoves(position);
    if(moves.empty()) {
        // An earlier mate has more depth remaining.
        return {generator.inCheck(position) ? -kMateScore - depth : 0, std::nullopt};
    }
    if(depth == 0)
        return {evaluateMaterial(position), std::nullopt};

    SearchResult best{-kInfinity, std::nullopt};
    for(auto move : moves) {
        position.makeMove(move);
        int score = -negamax(position, depth - 1, -beta, -alpha).score;
        position.undoMove();
        if(score > best.score)
            best = {score, move};
        alpha = std::max(alpha, score);
        if(alpha >= beta)
            break;
    }
    return best;
}

}

std::optional<Move> findBestMove(const Position& position, int depth) {
    if(depth < 1 || depth > kMaxSearchDepth)
        throw std::invalid_argument("Search depth must be between 1 and " + std::to_string(kMaxSearchDepth));

    Position working = position;
    // Material and mate scores do not use FEN counters. Leave room for simulated plies.
    working.halfmoveClock = 0;
    working.fullmoveNumber = 1;
    return negamax(working, depth, -kInfinity, kInfinity).move;
}
