#pragma once

#include "engine_components/primitives/cvalues.hpp"

#include <string>
#include <vector>

class Move {
public:
    Move() = default;
    Move(u16 other) : data_(other) {}
    Move(u16 from, u16 to, u16 flags);

    void setFrom(u16 from);
    void setTo(u16 to);
    void setFlags(u16 flags);

    u16 getFrom() const;
    u16 getTo() const;
    u16 getFlags() const;
    std::string toUci() const;

    operator u16() const { return data_; }
    Move& operator=(u16 other) {
        data_ = other;
        return *this;
    }

    enum Flags : u16 {
        Quiet = 0b0000,
        DoublePush = 0b0001,
        KingsideCastle = 0b0010,
        QueensideCastle = 0b0011,
        Capture = 0b1000,
        Captures = 0b1111,
        EnPassant = 0b1010,
        Promotions = 0b0111,
        PromotionCaptures = 0b1100,
        PromoteToKnight = 0b0100,
        PromoteToBishop = 0b0101,
        PromoteToRook = 0b0110,
        PromoteToQueen = 0b0111,
        CapturePromoteToKnight = 0b1100,
        CapturePromoteToBishop = 0b1101,
        CapturePromoteToRook = 0b1110,
        CapturePromoteToQueen = 0b1111,
    };

private:
    u16 data_ = 0;
    static constexpr u16 kSquareMask = 0b111111;
    static constexpr u16 kFlagMask = 0b1111;
};

using MoveList = std::vector<Move>;
