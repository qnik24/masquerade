# Masquerade

Masquerade is a C++ chess engine with a fixed-depth Universal Chess Interface (UCI) loop. It replays legal moves and chooses a reply using material evaluation and alpha-beta search.

## Build and run

Use CMake 4.0 or newer, Ninja and a C++23 compiler. From the repository root, run

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
.\bin\masquerade.exe
```

With Visual Studio 2022 and the C++ toolset installed, you can also generate an x64 solution and build Release.

```powershell
cmake -S . -B build-vs -G "Visual Studio 17 2022" -A x64
cmake --build build-vs --config Release
ctest --test-dir build-vs -C Release --output-on-failure
.\bin\Release\masquerade.exe
```

The executable waits for commands on standard input. To run the original demo, pass `--demo`. It prints `4` for the double check from the rook on d3 and bishop on f8. The white king on d6 can escape to e5, c6, e6 or c7.

## UCI session

This PowerShell command replays the opening of Fool's Mate and asks for Black's reply.

```powershell
"uci", "isready", "position startpos moves f2f3 e7e5 g2g4", "go depth 1", "quit" | .\bin\masquerade.exe
```

```text
id name Masquerade
id author k0ylu
uciok
readyok
bestmove d8h4
```

Use `position startpos` or `position fen <six FEN fields>`, optionally followed by `moves` and a list of coordinate moves. Use king coordinates for castling (`e1g1`) and a lowercase piece suffix for promotion (`a7a8n`). An invalid FEN or replay move produces an `info string` diagnostic and preserves the previous position.

Bare `go` searches three plies. `go depth N` accepts one through four plies. Search runs synchronously and reports one `bestmove`. To play that move, include it in the next `position` command. Checkmate and stalemate return `bestmove 0000`. Use `quit` or close standard input to exit.

## Source map

| Location under `code/` | Responsibility |
| --- | --- |
| `main.cpp` | Starts the UCI loop or runs the double-check demo with `--demo`. |
| `engine.hpp`, `engine.cpp` | Handles UCI commands and replays moves on the current position. |
| `engine_components/search.*` | Scores material and terminal positions and selects a legal move with alpha-beta negamax. |
| `engine_components/position.*` | Validates FEN and holds per-piece bitboards, occupancies, a mailbox, move counters and undo records. Malformed fields throw `std::invalid_argument`. |
| `engine_components/attack_tables.*` | Builds pawn, knight and king attack masks and occupancy-indexed magic tables for sliding pieces. |
| `engine_components/move_generator.*` | Generates ordinary and special moves and checks king safety using the occupancy after each move. |
| `engine_components/primitives/` | Defines square indices (a1 = 0, h8 = 63), board masks, bit operations and 16-bit moves (6 source bits, 6 destination bits, 4 flag bits). |

The regression suite covers move generation, search and the UCI transcript. [Codebase review](docs/codebase-review.md)
