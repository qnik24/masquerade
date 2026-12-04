#pragma once

#include "engine_components/position.hpp"

#include <optional>

inline constexpr int kMaxSearchDepth = 4;

// Depth is measured in plies, from 1 through kMaxSearchDepth.
// Returns no move when the side to move is checkmated or stalemated.
std::optional<Move> findBestMove(const Position& position, int depth);
