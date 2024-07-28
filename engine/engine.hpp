#ifndef ENGINE
#define ENGINE

#include "chess/moveGenerator.hpp"
#include "chess/position.hpp"

class EngineUCI {
public:

private:
	MoveGenerator mGen;
	Position position;
};

#endif // !ENGINE
