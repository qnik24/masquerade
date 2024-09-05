#include "position.hpp"

#include <iostream>

bool Position::initPieces(std::string piecePlacements) {
	u16 rank = rank_8, file = file_a;
	memset(mailbox, null_square, SQUARE_LIMIT);

	for (auto c : piecePlacements) {
		if (c == '/') {
			--rank;
			file = file_a;
		}
		else if (std::isdigit(c))
			file += c - '0';
		else {
			bool color = std::isupper(c);
			u16 idx = rank * 8 + file;
			occupancies[occupancy].set(idx);
			occupancies[color].set(idx);
			switch (tolower(c)) {
			// if white, add an 8 to denote
			case 'p':
				pieceBitmaps[color][pawn].set(idx);
				mailbox[idx] = 8 * color | pawn;
				break;
			case 'n':
				pieceBitmaps[color][knight].set(idx);
				mailbox[idx] = 8 * color | knight;
				break;
			case 'b':
				pieceBitmaps[color][bishop].set(idx);
				mailbox[idx] = 8 * color | bishop;
				break;
			case 'r':
				pieceBitmaps[color][rook].set(idx);
				mailbox[idx] = 8 * color | rook;
				break;
			case 'q':
				pieceBitmaps[color][queen].set(idx);
				mailbox[idx] = 8 * color | queen;
				break;
			case 'k':
				pieceBitmaps[color][king].set(idx);
				mailbox[idx] = 8 * color | king;
				break;
			default:
				fputs("Unknown piece!", stderr);
				return false;
			}
			++file;
		}
	}
	return true;
}

bool Position::initCastling(std::string castlingRights) {
	for (char c : castlingRights) {
		// KQkq 
		switch (c) {
		case 'K':
			history[ply].setCastlingRight(UMInfo::wKINGSIDE);
			break;
		case 'Q':
			history[ply].setCastlingRight(UMInfo::wQUEENSIDE);
			break;
		case 'k':
			history[ply].setCastlingRight(UMInfo::bKINGSIDE);
			break;
		case 'q':
			history[ply].setCastlingRight(UMInfo::bQUEENSIDE);
			break;
		default:
			break;
		}
	}

	return true;
}

Position::Position(std::string fenString) {
	std::vector<std::string> fenTokens;
	size_t subs_b = 0, subs_e = fenString.find_first_of(' ', subs_b);
	while (subs_e != std::string::npos) {
		fenTokens.push_back(fenString.substr(subs_b, subs_e - subs_b));
		subs_b = subs_e + 1;
		subs_e = fenString.find_first_of(' ', subs_b);
	}

	if (subs_b < fenString.size())
		fenTokens.push_back(fenString.substr(subs_b));

	if (fenTokens.size() < 6) {
		fputs("Not enough FEN tokens provided!", stderr);
		exit(1);
	}

	// parse the sideToMove
	if (fenTokens[1][0] == 'w')
		sideToMove = white;
	else if (fenTokens[1][0] == 'b')
		sideToMove = black;
	else {
		fputs("Unkown character for side to move!", stderr);
		exit(1);
	}

	try {
		ply = std::stoull(fenTokens[4]);
	}
	catch (const std::invalid_argument& e) {
		fputs(("Invalid argument: " + std::string(e.what()) + "\n").c_str(), stderr);
	}
	catch (const std::out_of_range& e) {
		fputs(("Out of range: " + std::string(e.what()) + "\n").c_str(), stderr);
	}

	// parse en passant square
	if (fenTokens[3][0] == '-')
		history[ply].en_passant = null_square;
	else {
		history[ply].en_passant = (fenTokens[3][0] - 'a') + 8 * (fenTokens[3][1] - '1');
		if (history[ply].en_passant < a1 || history[ply].en_passant > h8) {
			fputs("Not valid en passant square!", stderr);
			exit(1);
		}
	}

	if (!initPieces(fenTokens[0])) {
		fputs("Could not initialize pieces!", stderr);
		exit(1);
	}

	if (!initCastling(fenTokens[2])) {
		fputs("Could not initialize castling rights!", stderr);
		exit(1);
	}
}