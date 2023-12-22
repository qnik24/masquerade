#include <iostream>
#include "chess/attack_tables.h"

// debug purposes
using std::cout;
using std::endl;

int main(int argv, char* argc[]) {
	// always call this first
	initAttackTables();
	
	CBitmap occ;
	occ.set(e5);
	occ.set(f4);
	occ.set(d3);
	cout << bishopAttacks(e4, occ).ppbb() << endl;

	return EXIT_SUCCESS;
}