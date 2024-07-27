#include "moveGenerator.hpp"

// ---------------------------- BASIC PIECE INITS -----------------------------------------------

template<bool side>
u64 MoveGenerator::initPawnAttack(u16 sq) {
	bitmap attackMap = sq;
	u64 notFA = ~kFileMask[file_a];
	u64 notFH = ~kFileMask[file_h];

	if (!side)
		return ((attackMap << 7) & notFH) | ((attackMap << 9) & notFA);
	else
		return ((attackMap >> 7) & notFA) | ((attackMap >> 9) & notFH);
}

u64 MoveGenerator::initKnightAttack(u16 sq) {
	bitmap attackMap = sq;
	u64 notFA = ~kFileMask[file_a];
	u64 notFH = ~kFileMask[file_h];
	u64 notFAB = ~(kFileMask[file_a] | kFileMask[file_b]);
	u64 notFGH = ~(kFileMask[file_g] | kFileMask[file_h]);

	return ((attackMap >> 17) & notFH) | ((attackMap >> 15) & notFA) |
		((attackMap >> 10) & notFGH) | ((attackMap >> 6) & notFAB) |
		((attackMap << 17) & notFA) | ((attackMap << 15) & notFH) |
		((attackMap << 10) & notFAB) | ((attackMap << 6) & notFGH);
}

u64 MoveGenerator::initKingAttack(u16 sq) {
	bitmap attackMap = sq;
	u64 notFA = ~kFileMask[file_a];
	u64 notFH = ~kFileMask[file_h];

	return (((attackMap >> 1) | (attackMap >> 9) | (attackMap << 7)) & notFH) |
		(((attackMap << 1) | (attackMap << 9) | (attackMap >> 7)) & notFA) |
		(attackMap << 8) | (attackMap >> 8);
}

// ---------------------------- SLIDING PIECE INITS -----------------------------------------------

// sliding piece helpers
bitmap MoveGenerator::genEdgeMap(u16 sq) {
	return ((kRankMask[rank_1] | kRankMask[rank_8]) & ~kRankMask[sq / 8]) |
	((kFileMask[file_a] | kFileMask[file_h]) & ~kFileMask[sq % 8]);
}

bitmap MoveGenerator::reverse(bitmap b) {
	b = (b & 0x5555555555555555) << 1 | (b >> 1) & 0x5555555555555555;
	b = (b & 0x3333333333333333) << 2 | (b >> 2) & 0x3333333333333333;
	b = (b & 0x0f0f0f0f0f0f0f0f) << 4 | (b >> 4) & 0x0f0f0f0f0f0f0f0f;
	b = (b & 0x00ff00ff00ff00ff) << 8 | (b >> 8) & 0x00ff00ff00ff00ff;

	return (b << 48) | ((b & 0xffff0000) << 16) |
		((b >> 16) & 0xffff0000) | (b >> 48);
}

bitmap MoveGenerator::sliderAttacks(u16 idx, bitmap occupancy, bitmap mask) {
	bitmap sqBM; sqBM.set(idx);
	bitmap mAndo = mask & occupancy;
	return ((mAndo - sqBM * 2) ^ reverse(reverse(mAndo) - reverse(sqBM) * 2)) & mask;
}

inline u64 MoveGenerator::sHash(bitmap occupancy, magicBlock mBlock)
{
	return (((occupancy & mBlock.occupationFilterMask) * mBlock.kMagicValue) >> mBlock.shift);
}

// piece specific sliding attack helpers
bitmap MoveGenerator::initRookAttack(u16 sq, bitmap occupancy) {
	 return sliderAttacks(sq, occupancy, kRankMask[sq / 8]) | sliderAttacks(sq, occupancy, kFileMask[sq % 8]);
}

bitmap MoveGenerator::initBishopAttack(u16 sq, bitmap occupancy) {
	return sliderAttacks(sq, occupancy, kDiagonalMask[7 + (sq / 8) - (sq % 8)]) | sliderAttacks(sq, occupancy, kAntiDiagonalMask[(sq / 8) + (sq % 8)]);
}

void MoveGenerator::initRookBlock(u16 sq) {
	bitmap edges = genEdgeMap(sq);
	bitmap occupancy = 0ull;

	// init block data
	rookBlocks[sq].kMagicValue = kRookMagics[sq];
	rookBlocks[sq].occupationFilterMask = initRookAttack(sq, 0ull) & ~edges;
	rookBlocks[sq].shift = 64 - rookBlocks[sq].occupationFilterMask.count();

	if(sq != h8)
		rookBlocks[sq + 1].blockPointer = rookBlocks[sq].blockPointer + (1ull << rookBlocks[sq].occupationFilterMask.count());

	do {
		u64 hash = sHash(occupancy, rookBlocks[sq]);
		rookBlocks[sq].blockPointer[hash] = initRookAttack(sq, occupancy);
		occupancy = (occupancy - rookBlocks[sq].occupationFilterMask) & rookBlocks[sq].occupationFilterMask;
	} while (occupancy != 0ull);
}

void MoveGenerator::initBishopBlock(u16 sq) {
	bitmap edges = genEdgeMap(sq);
	bitmap occupancy = 0ull;

	// init block data
	bishopBlocks[sq].kMagicValue = kBishopMagics[sq];
	bishopBlocks[sq].occupationFilterMask = initBishopAttack(sq, 0ull) & ~edges;
	bishopBlocks[sq].shift = 64 - bishopBlocks[sq].occupationFilterMask.count();

	if (sq != h8)
		bishopBlocks[sq + 1].blockPointer = bishopBlocks[sq].blockPointer + (1ull << bishopBlocks[sq].occupationFilterMask.count());

	do {
		u64 hash = sHash(occupancy, bishopBlocks[sq]);
		bishopBlocks[sq].blockPointer[hash] = initBishopAttack(sq, occupancy);
		occupancy = (occupancy - bishopBlocks[sq].occupationFilterMask) & bishopBlocks[sq].occupationFilterMask;
	} while (occupancy != 0ull);
}

// ---------------------------- CONSTRUCTOR WITH INITS -----------------------------------------------

MoveGenerator::MoveGenerator() {
	// set the first block to the beginning of the memory pool
	rookBlocks[a1].blockPointer = rookMemPool.data();
	bishopBlocks[a1].blockPointer = bishopMemPool.data();

	for (u16 idx = a1; idx < SQUARE_LIMIT; ++idx) {
		pawnAttacks[white][idx] = initPawnAttack<white>(idx);
		pawnAttacks[black][idx] = initPawnAttack<black>(idx);
		knightAttacks[idx] = initKnightAttack(idx);
		kingAttacks[idx] = initKingAttack(idx);
		initRookBlock(idx);
		initBishopBlock(idx);
	}
}

// ---------------------------- ATTACK GETTER -----------------------------------------------

// make these inline later, as these don't need to be public
bitmap MoveGenerator::pawnAttack(u16 sq, bool side) {
	return pawnAttacks[side][sq];
}

bitmap MoveGenerator::knightAttack(u16 sq) {
	return knightAttacks[sq];
}

bitmap MoveGenerator::kingAttack(u16 sq) {
	return kingAttacks[sq];
}

bitmap MoveGenerator::rookAttack(u16 sq, bitmap occupancy) {
	return rookBlocks[sq].blockPointer[sHash(occupancy, rookBlocks[sq])];
}


bitmap MoveGenerator::bishopAttack(u16 sq, bitmap occupancy) {
	return bishopBlocks[sq].blockPointer[sHash(occupancy, bishopBlocks[sq])];
}