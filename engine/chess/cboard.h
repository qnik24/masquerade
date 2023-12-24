#pragma once

#include <string>
#include <memory>

#include "cprimitives.h"
#include "attack_tables.h"

struct CastleRights {
	CastleRights() : mRights(0) {}

	void setwKingSide() { mRights |= 1ull << wKINGSIDE; }
	void setwQueenSide() { mRights |= 1ull << wQUEENSIDE; }
	void setbKingSide() { mRights |= 1ull << bKINGSIDE; }
	void setbQueenSide() { mRights |= 1ull << bQUEENSIDE; }

	void popwKingSide() { mRights &= ~(1ull << wKINGSIDE); }
	void popwQueenSide() { mRights &= ~(1ull << wQUEENSIDE); }
	void popbKingSide() { mRights &= ~(1ull << bKINGSIDE); }
	void popbQueenSide() { mRights &= ~(1ull << bQUEENSIDE); }

	bool canwKingSide() { return mRights & 1ull << wKINGSIDE; }
	bool canwQueenSide() { return mRights & 1ull << wQUEENSIDE; }
	bool canbKingSide() { return mRights & 1ull << bKINGSIDE; }
	bool canbQueenSide() { return mRights & 1ull << bQUEENSIDE; }

	enum { wKINGSIDE = 1, wQUEENSIDE = 2, bKINGSIDE = 4, bQUEENSIDE = 8 };
	uint8_t mRights;
};

class CBoard {
	CBoard();
	CBoard(std::string fenString) { setFromFEN(fenString); };

	void setFromFEN(std::string fenString);

private:
	CBitmap ptboards[PIECE_LIMIT];
	unsigned Squares[SQUARE_LIMIT];
	bool sideToMove = 0;
	CastleRights cRights;
};