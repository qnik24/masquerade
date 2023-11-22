#include <iostream>
#include "chess/cprimitives.h"

// debug purposes
using std::cout;
using std::endl;

int main(int argv, char* argc[]) {
	CBitmap test = { a1, h8, g7, a4, a8, b5, c4 };
	cout << test.ppbb() << endl;

	return EXIT_SUCCESS;
}