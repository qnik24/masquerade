#include <iostream>

#include "chess/moveGenerator.hpp"
#include "chess/position.hpp"

int main(int argc, char argv[]) {
	MoveGenerator mGen;
	Position position("r1bqkbnr/pppppppp/8/2n5/4P3/8/PPPP1PPP/RNBQKBNR w KQkq - 0 1");
	
	bitmap occupancy = {c5};
	std::cout << mGen.bishopAttack(e4, occupancy).asStringMap() << std::endl;

	return EXIT_SUCCESS;
}