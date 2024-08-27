#ifndef ENGINE
#define ENGINE

#include "engine_components/moveGenerator.hpp"
#include "engine_components/position.hpp"

class EngineUCI {
public:

private:
	MoveGenerator mGen;
	Position position;
};

#endif // !ENGINE
