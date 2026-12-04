#include "engine.hpp"
#include "engine_components/move_generator.hpp"
#include "engine_components/position.hpp"

#include <iostream>
#include <string_view>

int main(int argc, char* argv[]) {
    if(argc == 1) {
        EngineUCI{}.run(std::cin, std::cout);
        return 0;
    }
    if(argc == 2 && std::string_view(argv[1]) == "--demo") {
        const Position position("k4b2/8/3K4/8/8/3r4/8/8 w - - 0 1");
        std::cout << MoveGenerator{}.generateMoves(position).size() << '\n';
        return 0;
    }
    std::cerr << "Usage: masquerade [--demo]\n";
    return 1;
}
