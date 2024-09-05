#include "attack_tables.h"

std::array<std::array<bitmap, SQUARE_LIMIT>, COLOR_LIMIT> pawnAttacks;
std::array<bitmap, SQUARE_LIMIT> knightAttacks;
std::array<bitmap, SQUARE_LIMIT> kingAttacks;

std::array<bitmap, 102400> rookMemPool;
std::array<magicBlock, SQUARE_LIMIT> rookBlocks;

std::array<bitmap, 5248> bishopMemPool;
std::array<magicBlock, SQUARE_LIMIT> bishopBlocks;

const u64 kRookMagics[SQUARE_LIMIT] = {
	0xA180022080400230ull, 0x0040100040022000ull, 0x0080088020001002ull, 0x0080080280841000ull,
	0x4200042010460008ull, 0x04800A0003040080ull, 0x0400110082041008ull, 0x008000A041000880ull,
	0x10138001A080C010ull, 0x0000804008200480ull, 0x00010011012000C0ull, 0x0022004128102200ull,
	0x000200081201200Cull, 0x202A001048460004ull, 0x0081000100420004ull, 0x4000800380004500ull,
	0x0000208002904001ull, 0x0090004040026008ull, 0x0208808010002001ull, 0x2002020020704940ull,
	0x8048010008110005ull, 0x6820808004002200ull, 0x0A80040008023011ull, 0x00B1460000811044ull,
	0x4204400080008EA0ull, 0xB002400180200184ull, 0x2020200080100380ull, 0x0010080080100080ull,
	0x2204080080800400ull, 0x0000A40080360080ull, 0x02040604002810B1ull, 0x008C218600004104ull,
	0x8180004000402000ull, 0x488C402000401001ull, 0x4018A00080801004ull, 0x1230002105001008ull,
	0x8904800800800400ull, 0x0042000C42003810ull, 0x008408110400B012ull, 0x0018086182000401ull,
	0x2240088020C28000ull, 0x001001201040C004ull, 0x0A02008010420020ull, 0x0010003009010060ull,
	0x0004008008008014ull, 0x0080020004008080ull, 0x0282020001008080ull, 0x50000181204A0004ull,
	0x48FFFE99FECFAA00ull, 0x48FFFE99FECFAA00ull, 0x497FFFADFF9C2E00ull, 0x613FFFDDFFCE9200ull,
	0xFFFFFFE9FFE7CE00ull, 0xFFFFFFF5FFF3E600ull, 0x0010301802830400ull, 0x510FFFF5F63C96A0ull,
	0xEBFFFFB9FF9FC526ull, 0x61FFFEDDFEEDAEAEull, 0x53BFFFEDFFDEB1A2ull, 0x127FFFB9FFDFB5F6ull,
	0x411FFFDDFFDBF4D6ull, 0x0801000804000603ull, 0x0003FFEF27EEBE74ull, 0x7645FFFECBFEA79Eull
};

const u64 kBishopMagics[SQUARE_LIMIT] = {
	0xFFEDF9FD7CFCFFFFull, 0xFC0962854A77F576ull, 0x5822022042000000ull, 0x2CA804A100200020ull,
	0x0204042200000900ull, 0x2002121024000002ull, 0xFC0A66C64A7EF576ull, 0x7FFDFDFCBD79FFFFull,
	0xFC0846A64A34FFF6ull, 0xFC087A874A3CF7F6ull, 0x1001080204002100ull, 0x1810080489021800ull,
	0x0062040420010A00ull, 0x5028043004300020ull, 0xFC0864AE59B4FF76ull, 0x3C0860AF4B35FF76ull,
	0x73C01AF56CF4CFFBull, 0x41A01CFAD64AAFFCull, 0x040C0422080A0598ull, 0x4228020082004050ull,
	0x0200800400E00100ull, 0x020B001230021040ull, 0x7C0C028F5B34FF76ull, 0xFC0A028E5AB4DF76ull,
	0x0020208050A42180ull, 0x001004804B280200ull, 0x2048020024040010ull, 0x0102C04004010200ull,
	0x020408204C002010ull, 0x02411100020080C1ull, 0x102A008084042100ull, 0x0941030000A09846ull,
	0x0244100800400200ull, 0x4000901010080696ull, 0x0000280404180020ull, 0x0800042008240100ull,
	0x0220008400088020ull, 0x04020182000904C9ull, 0x0023010400020600ull, 0x0041040020110302ull,
	0xDCEFD9B54BFCC09Full, 0xF95FFA765AFD602Bull, 0x1401210240484800ull, 0x0022244208010080ull,
	0x1105040104000210ull, 0x2040088800C40081ull, 0x43FF9A5CF4CA0C01ull, 0x4BFFCD8E7C587601ull,
	0xFC0FF2865334F576ull, 0xFC0BF6CE5924F576ull, 0x80000B0401040402ull, 0x0020004821880A00ull,
	0x8200002022440100ull, 0x0009431801010068ull, 0xC3FFB7DC36CA8C89ull, 0xC3FF8A54F4CA2C89ull,
	0xFFFFFCFCFD79EDFFull, 0xFC0863FCCB147576ull, 0x040C000022013020ull, 0x2000104000420600ull,
	0x0400000260142410ull, 0x0800633408100500ull, 0xFC087E8E4BB2F736ull, 0x43FF9E4EF4CA2C89ull
};

// ---------------------------- BASIC PIECE INITS -----------------------------------------------

template<bool side>
u64 initPawnAttack(u16 sq) {
	bitmap attackMap = sq;
	u64 notFA = ~kFileMask[file_a];
	u64 notFH = ~kFileMask[file_h];

	if (side)
		return ((attackMap << 7) & notFH) | ((attackMap << 9) & notFA);
	else
		return ((attackMap >> 7) & notFA) | ((attackMap >> 9) & notFH);
}

u64 initKnightAttack(u16 sq) {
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

u64 initKingAttack(u16 sq) {
	bitmap attackMap = sq;
	u64 notFA = ~kFileMask[file_a];
	u64 notFH = ~kFileMask[file_h];

	return (((attackMap >> 1) | (attackMap >> 9) | (attackMap << 7)) & notFH) |
		(((attackMap << 1) | (attackMap << 9) | (attackMap >> 7)) & notFA) |
		(attackMap << 8) | (attackMap >> 8);
}

// ---------------------------- SLIDING PIECE INITS -----------------------------------------------

// sliding piece helpers
bitmap genEdgeMap(u16 sq) {
	return ((kRankMask[rank_1] | kRankMask[rank_8]) & ~kRankMask[sq / 8]) |
		((kFileMask[file_a] | kFileMask[file_h]) & ~kFileMask[sq % 8]);
}

bitmap reverse(bitmap b) {
	b = (b & 0x5555555555555555) << 1 | (b >> 1) & 0x5555555555555555;
	b = (b & 0x3333333333333333) << 2 | (b >> 2) & 0x3333333333333333;
	b = (b & 0x0f0f0f0f0f0f0f0f) << 4 | (b >> 4) & 0x0f0f0f0f0f0f0f0f;
	b = (b & 0x00ff00ff00ff00ff) << 8 | (b >> 8) & 0x00ff00ff00ff00ff;

	return (b << 48) | ((b & 0xffff0000) << 16) |
		((b >> 16) & 0xffff0000) | (b >> 48);
}

bitmap sliderAttacks(u16 idx, bitmap occupancy, bitmap mask) {
	bitmap sqBM; sqBM.set(idx);
	bitmap mAndo = mask & occupancy;
	return ((mAndo - sqBM * 2) ^ reverse(reverse(mAndo) - reverse(sqBM) * 2)) & mask;
}

inline u64 sHash(bitmap occupancy, magicBlock mBlock)
{
	return (((occupancy & mBlock.occupationFilterMask) * mBlock.kMagicValue) >> mBlock.shift);
}

// piece specific sliding attack helpers
bitmap initRookAttack(u16 sq, bitmap occupancy) {
	return sliderAttacks(sq, occupancy, kRankMask[sq / 8]) | sliderAttacks(sq, occupancy, kFileMask[sq % 8]);
}

bitmap initBishopAttack(u16 sq, bitmap occupancy) {
	return sliderAttacks(sq, occupancy, kDiagonalMask[7 + (sq / 8) - (sq % 8)]) | sliderAttacks(sq, occupancy, kAntiDiagonalMask[(sq / 8) + (sq % 8)]);
}

void initRookBlock(u16 sq) {
	bitmap edges = genEdgeMap(sq);
	bitmap occupancy = 0ull;

	// init block data
	rookBlocks[sq].kMagicValue = kRookMagics[sq];
	rookBlocks[sq].occupationFilterMask = initRookAttack(sq, 0ull) & ~edges;
	rookBlocks[sq].shift = 64 - rookBlocks[sq].occupationFilterMask.count();

	if (sq != h8)
		rookBlocks[sq + 1].blockPointer = rookBlocks[sq].blockPointer + (1ull << rookBlocks[sq].occupationFilterMask.count());

	do {
		u64 hash = sHash(occupancy, rookBlocks[sq]);
		rookBlocks[sq].blockPointer[hash] = initRookAttack(sq, occupancy);
		occupancy = (occupancy - rookBlocks[sq].occupationFilterMask) & rookBlocks[sq].occupationFilterMask;
	} while (occupancy != 0ull);
}

void initBishopBlock(u16 sq) {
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

void initAttackTables() {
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
