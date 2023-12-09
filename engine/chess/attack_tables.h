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

extern const Magic RookTable[SQUARE_LIMIT];
extern const Magic BishopTable[SQUARE_LIMIT];

void initAttackTables();

inline CBitmap pawnAttacks(bool color, CSquare position) {
	return kPawnAttacks[color][position];
}

inline CBitmap knightAttacks(CSquare position) {
	return kKnightAttacks[position];
}
inline CBitmap kingAttacks(CSquare position) {
	return kKingAttacks[position];
}
