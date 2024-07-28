#include <iostream>

#include "chess/moveGenerator.hpp"
#include "chess/position.hpp"

int main(int argc, char argv[]) {
	MoveGenerator mGen;
	Position position;
	
	bitmap occupancy = {c5};
	std::cout << mGen.bishopAttack(e4, occupancy).asStringMap() << std::endl;

	return EXIT_SUCCESS;
}