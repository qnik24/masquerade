#include <iostream>

#include "engine_components/moveGenerator.hpp"
#include "engine_components/position.hpp"

int main(int argc, char argv[]) {
	MoveGenerator mGen;
	Position position("k4b2/8/3K4/8/8/3r4/8/8 w - - 0 1");

	auto mlist = mGen.generateMoves(position);

	std::cout << mlist.size() << std::endl;

	return EXIT_SUCCESS;
}