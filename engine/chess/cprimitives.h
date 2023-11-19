#pragma once

#include <assert.h>

#include "cvalues.h"

class CSquare {
public:
	constexpr CSquare() : m_index(0) {}
	constexpr CSquare(unsigned idx) : m_index(idx) {}
    
    static bool isValidCoordinate(unsigned file, unsigned rank) {
        return (0 <= file && file <= 7) && (0 <= rank && rank <= 7);
    }

    static CSquare makeSquare(unsigned file, unsigned rank) {
        assert(isValidCoordinate(file, rank));
        return (rank << 3) + file;
    }

    // GETTERS
    unsigned getFile() const {
        return m_index % 8;
    }

    unsigned getRank() const {
        return m_index / 8;
    }

    unsigned getDiagonal() const {
        return 7 + getRank() - getFile();
    }

    unsigned getAntiDiagonal() const {
        return getRank() + getFile();
    }

    const char* notation() const {
        return SQ2STR[m_index];
    }

private:
	unsigned m_index;

};