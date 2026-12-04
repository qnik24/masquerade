#include "engine.hpp"
#include "engine_components/move_generator.hpp"
#include "engine_components/search.hpp"

#include <algorithm>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

namespace {

Position readBasePosition(std::istream& command) {
    std::string token;
    command >> token;
    if(token == "startpos")
        return Position{};
    if(token != "fen")
        throw std::invalid_argument("Expected position startpos or position fen");

    std::string fen;
    for(int i = 0; i < 6; ++i) {
        if(!(command >> token))
            throw std::invalid_argument("FEN must contain six fields");
        if(i != 0)
            fen += ' ';
        fen += token;
    }
    return Position(std::move(fen));
}

Position readPosition(std::istream& command) {
    Position position = readBasePosition(command);
    std::string token;
    if(!(command >> token))
        return position;
    if(token != "moves")
        throw std::invalid_argument("Expected moves after position");

    const MoveGenerator generator;
    while(command >> token) {
        const auto moves = generator.generateMoves(position);
        auto found = std::ranges::find(moves, token, &Move::toUci);
        if(found == moves.end())
            throw std::invalid_argument("Illegal move " + token);
        position.makeMove(*found);
    }
    return position;
}

int readDepth(std::istream& command) {
    std::string token;
    if(!(command >> token))
        return 3;
    int depth;
    if(token != "depth" || !(command >> depth) || command >> token)
        throw std::invalid_argument("Expected go or go depth N");
    return depth;
}

}

void EngineUCI::run(std::istream& input, std::ostream& output) {
    for(std::string line; std::getline(input, line);) {
        std::istringstream command(std::move(line));
        std::string name;
        command >> name;
        try {
            if(name == "uci")
                output << "id name Masquerade\nid author qnik\nuciok" << std::endl;
            else if(name == "isready")
                output << "readyok" << std::endl;
            else if(name == "position")
                position_ = readPosition(command);
            else if(name == "go") {
                const auto move = findBestMove(position_, readDepth(command));
                output << "bestmove " << (move ? move->toUci() : "0000") << std::endl;
            }
            else if(name == "quit")
                return;
        }
        catch(const std::invalid_argument& error) {
            output << "info string " << error.what() << std::endl;
        }
        catch(const std::overflow_error& error) {
            output << "info string " << error.what() << std::endl;
        }
    }
}
