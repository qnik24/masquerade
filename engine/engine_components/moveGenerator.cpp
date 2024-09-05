#include "moveGenerator.hpp"

MoveGenerator::MoveGenerator() {
	initAttackTables();
}

inline bitmap MoveGenerator::pawnAttack(u16 sq, bool side) {
	return pawnAttacks[side][sq];
}

inline bitmap MoveGenerator::knightAttack(u16 sq) {
	return knightAttacks[sq];
}

inline bitmap MoveGenerator::kingAttack(u16 sq) {
	return kingAttacks[sq];
}

inline bitmap MoveGenerator::rookAttack(u16 sq, bitmap occupancy) {
	return rookBlocks[sq].blockPointer[sHash(occupancy, rookBlocks[sq])];
}


inline bitmap MoveGenerator::bishopAttack(u16 sq, bitmap occupancy) {
	return bishopBlocks[sq].blockPointer[sHash(occupancy, bishopBlocks[sq])];
}

inline bitmap MoveGenerator::queenAttack(u16 sq, bitmap occupancy) {
	return bishopBlocks[sq].blockPointer[sHash(occupancy, bishopBlocks[sq])] | rookBlocks[sq].blockPointer[sHash(occupancy, rookBlocks[sq])];
}

// DEBUG
#include <iostream>

template<u16 flags>
void MoveGenerator::packMove(u16 from, bitmap targets, MoveList& movelist) {
	while (targets) {
		u16 to = targets.poplsb();
		Move m;
		m.setFrom(from);
		m.setTo(to);
		m.setFlags(flags);
		movelist.push_back(m);
	}
}

bitmap MoveGenerator::generateDangerMap(Position position) {
	bitmap danger, temp;

	temp = position.pieceBitmaps[!position.sideToMove][pawn];
	while (temp)
		danger = danger | pawnAttack(temp.poplsb(), !position.sideToMove);

	temp = position.pieceBitmaps[!position.sideToMove][knight];
	while (temp)
		danger = danger | knightAttack(temp.poplsb());

	temp = position.pieceBitmaps[!position.sideToMove][king];
	while (temp)
		danger = danger | kingAttack(temp.poplsb());

	temp = position.pieceBitmaps[!position.sideToMove][rook];
	while (temp)
		danger = danger | rookAttack(temp.poplsb(),
			position.occupancies[occupancy] ^ position.pieceBitmaps[position.sideToMove][king]);

	temp = position.pieceBitmaps[!position.sideToMove][bishop];
	while (temp)
		danger = danger | bishopAttack(temp.poplsb(),
			position.occupancies[occupancy] ^ position.pieceBitmaps[position.sideToMove][king]);

	temp = position.pieceBitmaps[!position.sideToMove][queen];
	while (temp)
		danger = danger | queenAttack(temp.poplsb(),
			position.occupancies[occupancy] ^ position.pieceBitmaps[position.sideToMove][king]);

	return danger;
}

MoveList MoveGenerator::generateMoves(Position position) {
	// return list
	MoveList mList; mList.reserve(258);

	// quick access variables
	u16 kingSQ = position.pieceBitmaps[position.sideToMove][king].lsb();
	bool side = position.sideToMove, opp = !side;
	bitmap temp; // all purpose temp bitmap to store intermediate values

	// info needed for legal move generation
	bitmap danger = generateDangerMap(position);
	bitmap checkers, pinned, pushMask; { // make this less of a clusterfuck, looks noisy
		checkers = checkers | (knightAttack(kingSQ) & position.pieceBitmaps[opp][knight]) |
			(pawnAttack(kingSQ, !position.sideToMove) & position.pieceBitmaps[opp][pawn]);

		// maybe make a squares in between pre computed array later
		bitmap RookCandidates = rookAttack(kingSQ, position.occupancies[opp]) & position.pieceBitmaps[opp][rook];
		while (RookCandidates) {
			u16 sC = RookCandidates.lsb();
			bitmap sqBMap; sqBMap.set(kingSQ); sqBMap.set(sC);
			bitmap between = rookAttack(kingSQ, sqBMap) & rookAttack(sC, sqBMap);
			bitmap potentialPin = between & position.occupancies[side];
			
			if (potentialPin.count() == 0) {
				checkers.set(sC);
				pushMask = pushMask | between;
			}

			else if (potentialPin.count() == 1)
				pinned.set(sC);

			RookCandidates.pop(sC);
		}

		bitmap bishopCandidates = bishopAttack(kingSQ, position.occupancies[opp]) & position.pieceBitmaps[opp][bishop];
		while (bishopCandidates) {
			u16 sC = bishopCandidates.lsb();
			bitmap sqBMap; sqBMap.set(kingSQ); sqBMap.set(sC);
			bitmap between = bishopAttack(kingSQ, sqBMap) & bishopAttack(sC, sqBMap);
			bitmap potentialPin = between & position.occupancies[side];

			if (potentialPin.count() == 0) {
				checkers.set(sC);
				pushMask = pushMask | between;
			}

			else if (potentialPin.count() == 1)
				pinned.set(sC);

			bishopCandidates.pop(sC);
		}
	}

	temp = kingAttack(kingSQ) & ~position.occupancies[side] & ~danger;
	packMove<Move::QUIET>(kingSQ, temp & ~position.occupancies[opp], mList);
	packMove<Move::CAPTURE>(kingSQ, temp & position.occupancies[opp], mList);
	
	
	// if there is two (or more checkers, i don't even know if that can happen) just the king moves are allowed
	if (checkers.count() > 1)
		return mList;

	else if (checkers.count() == 1) {

		return mList;
	}

	return mList;
}
