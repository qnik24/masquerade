#include "cprimitives.h"

#include <iostream>

std::string CBitmap::ppbb() const {
	std::string mapString;
	for (int rank = RANK_8; rank >= RANK_1; --rank) {
		for (int file = FILE_A; file < FILE_LIMIT; ++file)
			mapString += isSet(CSquare::makeSquare(file, rank)) ? "# " : "o ";
		mapString += '\n';
	}
	return mapString;
}