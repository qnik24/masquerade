#pragma once

#include "engine_components/primitives/cvalues.hpp"

#include <initializer_list>
#include <string>

class Bitmap {
public:
    Bitmap() = default;
    Bitmap(u16 square) : map_(1ull << square) {}
    Bitmap(u64 bits) : map_(bits) {}
    Bitmap(std::initializer_list<u16> squares) {
        for(u16 square : squares)
            set(square);
    }

    operator u64() const { return map_; }
    Bitmap& operator=(u64 bits) {
        map_ = bits;
        return *this;
    }

    void set(u16 sq) { map_ |= 1ull << sq; }
    void pop(u16 sq) { map_ &= ~(1ull << sq); }
    u16 popLsb() {
        u16 sq = lsb();
        pop(sq);
        return sq;
    }

    bool get(u16 sq) const { return static_cast<bool>(map_ & (1ull << sq)); }
    u16 lsb() const;
    u16 count() const;

    std::string asStringMap() const;
    u64 asU64() const;

private:
    u64 map_ = 0;
};
