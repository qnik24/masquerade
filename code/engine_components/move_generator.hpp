#pragma once

#include "engine_components/position.hpp"
#include "engine_components/primitives/move.hpp"

class MoveGenerator {
public:
    MoveList generateMoves(const Position& position) const;
    bool inCheck(const Position& position) const;
};
