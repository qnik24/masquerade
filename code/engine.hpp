#pragma once

#include "engine_components/position.hpp"

#include <iosfwd>

class EngineUCI {
public:
    void run(std::istream& input, std::ostream& output);

private:
    Position position_;
};
