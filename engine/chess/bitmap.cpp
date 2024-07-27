#include "bitmap.hpp"

u16 bitmap::lsb() const {
	assert(map != 0);
#if defined(WINDOWS)
	unsigned long idx = 0;
	_BitScanForward64(&idx, map);
	return static_cast<u16>(idx);
#else
	return kDeBrujin[((m_Map & (0 - m_Map)) * 0x03f79d71b4cb0a89ull) >> 58];
#endif
}

u16 bitmap::count() const {
#if defined(WINDOWS)
	return static_cast<u16>(_mm_popcnt_u64(map));
#else
	uint64_t x = mMap;
	x -= (x >> 1) & 0x5555555555555555;
	x = (x & 0x3333333333333333) + ((x >> 2) & 0x3333333333333333);
	x = (x + (x >> 4)) & 0x0F0F0F0F0F0F0F0F;
	x = (x * 0x0101010101010101) >> 56;
	return x;
#endif
}

/*
bitmap bitmap::reversed() const {
	return *this;
}
*/

// DEBUG
std::string bitmap::asStringMap() const {
	std::string stringMap;

	for(short rank = rank_8; rank >= rank_1; --rank) {
		for(short file = file_a; file <= file_h; ++file) {
			if (get(rank * 8 + file))
				stringMap.append("# ");
			else
				stringMap.append(". ");
		}
		stringMap.push_back('\n');
	}

	return stringMap;

}
u64 bitmap::asU64() const {
	return map;
}