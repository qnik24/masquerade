#ifndef ATTACK_TABLES
#define	ATTACK_TABLES

#include <array>
#include "primitives/primitives.hpp"

struct magicBlock {
	bitmap* blockPointer = NULL;
	bitmap occupationFilterMask = 0ull;
	u64 kMagicValue = 0ull;
	u64 shift = 0ull;
};

extern std::array<std::array<bitmap, SQUARE_LIMIT>, COLOR_LIMIT> pawnAttacks;
extern std::array<bitmap, SQUARE_LIMIT> knightAttacks;
extern std::array<bitmap, SQUARE_LIMIT> kingAttacks;

extern std::array<bitmap, 102400> rookMemPool;
extern std::array<magicBlock, SQUARE_LIMIT> rookBlocks;

extern std::array<bitmap, 5248> bishopMemPool;
extern std::array<magicBlock, SQUARE_LIMIT> bishopBlocks;

void initAttackTables();
inline u64 sHash(bitmap occupancy, magicBlock mBlock);

#endif