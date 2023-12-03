#include <iostream>
#include "chess/attack_tables.h"

// debug purposes
using std::cout;
using std::endl;

int main(int argv, char* argc[]) {
	cout << ((knightAttacks(e4) | kingAttacks(e4)) & pawnAttacks(WHITE, e4)).ppbb() << endl;

	return EXIT_SUCCESS;
}