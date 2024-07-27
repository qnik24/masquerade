#include <iostream>
#include "chess/bitmap.hpp"
#include "chess/moveGenerator.hpp"

int main(int argc, char argv[]) {
	MoveGenerator mGen;
	bitmap occupancy = {c5};
	std::cout << mGen.bishopAttack(e4, occupancy).asStringMap() << std::endl;

	return EXIT_SUCCESS;
}