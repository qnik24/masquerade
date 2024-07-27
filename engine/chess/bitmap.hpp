#ifndef BITMAP
#define BITMAP

// add other platforms later?
#if defined(_MSC_VER) && defined(_WIN64)
#define WINDOWS
#include <nmmintrin.h>
#include <intrin.h>
#else
#define UNKNOWN
#endif

#include <initializer_list>
#include <string>
#include <cassert>
#include "cvalues.h"

class bitmap {
public:
    bitmap() : map(0) {};
    bitmap(u16 square) : map(1ull << square) {};
    bitmap(std::initializer_list<u16> sqs) : map(0) {
        for (u16 sq : sqs)
            map |= 1ull << sq;
    }

    bitmap(u64 other) : map(other) { };
    operator u64() const { return map; }
    bitmap& operator=(u64 other) { map = other; return *this; }

    void set(u16 sq) { map |= 1ull << sq; }
    void pop(u16 sq) { map &= ~(1ull << sq); }
    void poplsb() { pop(lsb()); }

    bool get(u16 sq) const { return static_cast<bool>(map & (1ull << sq)); }
    u16 lsb() const;
    u16 count() const;
    // maybe we dont need this one
    //bitmap reversed() const;

    // DEBUG
    std::string asStringMap() const;
    u64 asU64() const;

private:
	u64	map;
#ifdef UNKNOWN
    static constexpr unsigned kDeBrujin[64] = {
    0,  1, 48,  2, 57, 49, 28,  3,
    61, 58, 50, 42, 38, 29, 17,  4,
    62, 55, 59, 36, 53, 51, 43, 22,
    45, 39, 33, 30, 24, 18, 12,  5,
    63, 47, 56, 27, 60, 41, 37, 16,
    54, 35, 52, 21, 44, 32, 23, 11,
    46, 26, 40, 15, 34, 20, 31, 10,
    25, 14, 19,  9, 13,  8,  7,  6
};
#endif // UNKNOWN
};

#endif 
