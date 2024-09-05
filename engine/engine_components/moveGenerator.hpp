#ifndef MOVE_GEN
#define MOVE_GEN

#include <limits>
#include "position.hpp"
#include "primitives/primitives.hpp"
#include "attack_tables.h"

class MoveGenerator {
public:
	MoveGenerator();
	MoveList generateMoves(Position position);

private:
	bitmap pawnAttack(u16 sq, bool side);
	bitmap knightAttack(u16 sq);
	bitmap kingAttack(u16 sq);
	bitmap rookAttack(u16 sq, bitmap occupancy);
	bitmap bishopAttack(u16 sq, bitmap occupancy);
	bitmap queenAttack(u16 sq, bitmap occupancy);

	template<u16 flags>
	void packMove(u16 from, bitmap targets, MoveList& movelist);
	bitmap generateDangerMap(Position position);

};

#endif
