#include "cprimitives.h"

#include <iostream>

CBitmap CBitmap::reverse() const {
	// https://www.chessprogramming.org/Flipping_Mirroring_and_Rotating#Vertical
	unsigned long long retMap = m_Map;
	retMap = (retMap & 0x5555555555555555ull) << 1 | (retMap >> 1) & 0x5555555555555555ull;
	retMap = (retMap & 0x3333333333333333) << 2 | (retMap >> 2) & 0x3333333333333333;
	retMap = (retMap & 0x0f0f0f0f0f0f0f0f) << 4 | (retMap >> 4) & 0x0f0f0f0f0f0f0f0f;
	retMap = (retMap & 0x00ff00ff00ff00ff) << 8 | (retMap >> 8) & 0x00ff00ff00ff00ff;

	return (retMap << 48) | ((retMap & 0xffff0000) << 16) |
		((retMap >> 16) & 0xffff0000) | (retMap >> 48);
}

CSquare CBitmap::lsb() const {
	assert(m_Map != 0);
	return kDeBrujin[((m_Map & (0 - m_Map)) * 0x03f79d71b4cb0a89ull) >> 58];
}

long long CBitmap::count() const {
#if defined(_MSC_VER) && defined(_WIN64)
	return _mm_popcnt_u64(m_Map);
#else
	uint64_t x = mMap;
	x -= (x >> 1) & 0x5555555555555555;
	x = (x & 0x3333333333333333) + ((x >> 2) & 0x3333333333333333);
	x = (x + (x >> 4)) & 0x0F0F0F0F0F0F0F0F;
	x = (x * 0x0101010101010101) >> 56;
	return x;
#endif
}

std::string CBitmap::ppbb() const {
	std::string mapString;
	for (int rank = RANK_8; rank >= RANK_1; --rank) {
		for (int file = FILE_A; file < FILE_LIMIT; ++file)
			mapString += isSet(CSquare::makeSquare(file, rank)) ? "# " : "o ";
		mapString += '\n';
	}
	return mapString;
}