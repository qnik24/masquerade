#pragma once

#include <assert.h>
#include <string>

#if defined(_MSC_VER) && defined(_WIN64)
#include <nmmintrin.h>
#endif

#include "cvalues.h"

class CSquare {
public:
	constexpr CSquare() : m_index(0) {}
    constexpr CSquare(unsigned idx) : m_index(idx) {}
    constexpr CSquare(const CSquare& idx) : m_index(idx.m_index) {}
    
    static bool isValidCoordinate(unsigned file, unsigned rank) {
        return (0 <= file && file <= 7) && (0 <= rank && rank <= 7);
    }

    static CSquare makeSquare(unsigned file, unsigned rank) {
        assert(isValidCoordinate(file, rank));
        return (rank << 3) + file;
    }

    // GETTERS
    unsigned getFile() const { return m_index % 8; }
    unsigned getRank() const { return m_index / 8; }
    unsigned getDiagonal() const { return 7 + getRank() - getFile(); }
    unsigned getAntiDiagonal() const { return getRank() + getFile(); }
    const char* notation() const { return SQ2STR[m_index]; }

    operator unsigned() const { return m_index; }

private:
	unsigned m_index;

};

class CBitmap {
public:
    constexpr CBitmap() : m_Map(0) {}
    constexpr CBitmap(unsigned long long other) : m_Map(other) {}
    constexpr CBitmap(const CBitmap& other) : m_Map(other.m_Map) {}

    // FUNCS
    void set(CSquare idx) { m_Map |= (1ull << idx); }
    void pop(CSquare idx) { m_Map &= ~(1ull << idx); }
    CSquare poplsb() { CSquare sq = lsb(); pop(sq); return sq; }
    CBitmap reverse() const;


    // DO SPEED TESTS BETWEEN THESE TWO
    
    // 1
    // OVERLOAD OPS
    CBitmap& operator=(const CBitmap& other) { m_Map = other.m_Map; return *this; }
    CBitmap operator&(const CBitmap& other) { return m_Map & other.m_Map; }
    CBitmap operator|(const CBitmap& other) { return m_Map | other.m_Map; }
    CBitmap operator~() const { return ~m_Map; }
    CBitmap operator^(const CBitmap& other) { return m_Map ^ other.m_Map; }
    CBitmap operator<<(const unsigned& shift) { return m_Map << shift; }
    CBitmap operator>>(const unsigned& shift) { return m_Map >> shift;  }
    CBitmap operator-(const CBitmap& other) { return m_Map - other.m_Map; }
    CBitmap operator*(const unsigned long long& val) { return m_Map * val; }
    bool operator !=(const CBitmap& other) const { return m_Map != other.m_Map; }

    // 2
    // operator unsigned long long() const { return m_Map; }


    // GETTERS
    bool isSet(CSquare idx) const { return static_cast<bool>(m_Map & (1ull << idx)); }
    CSquare lsb() const;
    long long count() const;
    std::string ppbb() const;
    unsigned long long asULL() const { return m_Map; }

private:
    unsigned long long m_Map;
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
};