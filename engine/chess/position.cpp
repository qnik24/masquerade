#include "position.hpp"

bool Position::initPieces(std::string piecePlacements) {
	return false;
}

bool Position::initCastling(std::string castlingRights) {
	return false;
}

#include <iostream> // DEBUG purposes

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

	// parse en passant square
	if (fenTokens[3][0] == '-')
		en_passant = null_square;
	else {
		en_passant = (fenTokens[3][0] - 'a') + 8 * (fenTokens[3][1] - '1');
		if (en_passant < a1 || en_passant > h8) {
			fputs("Not valid en passant square!", stderr);
			exit(1);
		}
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

	if (!initPieces(fenTokens[0])) {
		fputs("Could not initialize pieces!", stderr);
		exit(1);
	}

	if (!initCastling(fenTokens[1])) {
		fputs("Could not initialize castling rights!", stderr);
		exit(1);
	}
}