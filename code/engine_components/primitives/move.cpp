#include "engine_components/primitives/move.hpp"

Move::Move(u16 from, u16 to, u16 flags) {
    setFrom(from);
    setTo(to);
    setFlags(flags);
}

void Move::setFrom(u16 from) {
    data_ = static_cast<u16>((data_ & ~kSquareMask) | (from & kSquareMask));
}

void Move::setTo(u16 to) {
    data_ = static_cast<u16>((data_ & ~(kSquareMask << 6)) | ((to & kSquareMask) << 6));
}

void Move::setFlags(u16 flags) {
    data_ = static_cast<u16>((data_ & ~(kFlagMask << 12)) | ((flags & kFlagMask) << 12));
}

u16 Move::getFrom() const {
    return static_cast<u16>(data_ & kSquareMask);
}

u16 Move::getTo() const {
    return static_cast<u16>((data_ >> 6) & kSquareMask);
}

u16 Move::getFlags() const {
    return static_cast<u16>((data_ >> 12) & kFlagMask);
}

std::string Move::toUci() const {
    std::string name;
    for(u16 square : {getFrom(), getTo()}) {
        name += static_cast<char>('a' + square % 8);
        name += static_cast<char>('1' + square / 8);
    }
    if(getFlags() & PromoteToKnight)
        name += "nbrq"[getFlags() & 3];
    return name;
}
