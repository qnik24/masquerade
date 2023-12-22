#pragma once

#include "cvalues.h"
#include "cprimitives.h"

struct Magic{
	CBitmap mask = 0ull;
	CBitmap* offset = nullptr;
	unsigned long long kMagicValue = 0ull;
	unsigned long long shift = 0ull;
};

extern const unsigned long long kRookMagics[64];
extern const unsigned long long kBishopMagics[64];

extern const CBitmap kPawnAttacks[COLOR_LIMIT][SQUARE_LIMIT];
extern const CBitmap kKnightAttacks[SQUARE_LIMIT];
extern const CBitmap kKingAttacks[SQUARE_LIMIT];

extern Magic RookTable[SQUARE_LIMIT];
extern Magic BishopTable[SQUARE_LIMIT];

void initAttackTables();
unsigned sliderIndex(CBitmap occupancy, Magic magic);

inline CBitmap pawnAttacks(CSquare position, bool color) {
	return kPawnAttacks[color][position];
}

inline CBitmap knightAttacks(CSquare position) {
	return kKnightAttacks[position];
}
inline CBitmap kingAttacks(CSquare position) {
	return kKingAttacks[position];
}

inline CBitmap rookAttacks(CSquare position, CBitmap occupancy) {
	return RookTable[position].offset[sliderIndex(occupancy, RookTable[position])];
}

inline CBitmap bishopAttacks(CSquare position, CBitmap occupancy) {
	return BishopTable[position].offset[sliderIndex(occupancy, BishopTable[position])];
}
