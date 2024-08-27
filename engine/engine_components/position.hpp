#ifndef POSITION
#define POSITION

#include <string>
#include <vector>
#include "primitives/primitives.hpp"

// UnMakeInfo : is this a horrible name?
struct UMInfo {
	UMInfo() : castlingRights(0), capturedPiece(0), en_passant(0), movement(0ull) {}
	// its a struct, everything is public my default
	void setCastlingRight(char right) { castlingRights |= (1 << right); }
	void popCastlingRight(char right) { castlingRights &= ~(1 << right); }
	bool getCastlingRight(char right) { return static_cast<bool>(castlingRights & (1 << right)); }

	enum : char { wKINGSIDE, wQUEENSIDE, bKINGSIDE, bQUEENSIDE };
	bitmap movement;
	char castlingRights;
	u16 capturedPiece;
	u16 en_passant;
};

struct Position {
public:
	Position(std::string fenString = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");

private:
	bool initPieces(std::string piecePlacements);
	bool initCastling(std::string castlingRights);

public:
	bitmap pieceBitmaps[COLOR_LIMIT][PIECE_LIMIT];
	bitmap occupancies[COLOR_LIMIT + 1]; // +1 for colorless occupancy
	char mailbox[SQUARE_LIMIT]; // just to get fast access to which piece is at which square
	bool sideToMove;
	u64 ply;
	UMInfo history[256]; // make this a vector later?
};

#endif // !POSITION

