#ifndef MOVE

#include <vector>
#include "cvalues.h"

class Move {
public:
	Move() : data(0) {}
	Move(u16 other) : data(other) {}
	Move(u16 from, u16 to, u16 flags);

	void setFrom(u16 from);
	void setTo(u16 from);
	void setFlags(u16 from);

	u16 getFrom();
	u16 getTo();
	u16 getFlags();

	operator u16() const { return data; }
	Move& operator=(u16 other) { data = other; return *this; }

public:
	enum Flags : u16 {
		QUIET = 0b0000, DOUBLE_PUSH = 0b0001,
		OO = 0b0010, OOO = 0b0011,
		CAPTURE = 0b1000,
		CAPTURES = 0b1111,
		EN_PASSANT = 0b1010,
		PROMOTIONS = 0b0111,
		PROMOTION_CAPTURES = 0b1100,
		PR_KNIGHT = 0b0100, PR_BISHOP = 0b0101, PR_ROOK = 0b0110, PR_QUEEN = 0b0111,
		PC_KNIGHT = 0b1100, PC_BISHOP = 0b1101, PC_ROOK = 0b1110, PC_QUEEN = 0b1111,
	};
private:
	u16 data;
	const u16 squareMask = 0b111111;
};


typedef std::vector<Move> MoveList;

#endif // !MOVE
