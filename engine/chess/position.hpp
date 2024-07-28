#ifndef POSITION
#define POSITION

#include <string>
#include <vector>
#include "primitives/primitives.hpp"

struct Position {
public:
	Position(std::string fenString = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");

private:
	bool initPieces(std::string piecePlacements);
	bool initCastling(std::string castlingRights);

public:
	bitmap whitePieces[PIECE_LIMIT];
	bitmap blackPieces[PIECE_LIMIT];
	bitmap occupancies[COLOR_LIMIT + 1]; // +1 for colorless occupancy
	char mailbox[SQUARE_LIMIT]; // just to get fast access to which piece is at which square
	bool sideToMove;
	u64 ply;
	u16 en_passant;
};

#endif // !POSITION

