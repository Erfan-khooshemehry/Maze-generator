# Maze Generator

A C++ desktop application that animates the Hunt-and-Kill maze generation algorithm. It carves white passages through a black 55 × 55 grid and keeps the finished maze visible until you close the window. Run it again to generate another layout.

## How it works

1. **Kill.** Walk to a randomly chosen unvisited neighbor, carving a passage at each step. Stop when every neighbor has already been visited.
2. **Hunt.** Scan the grid for an unvisited cell beside a visited one. Connect them and resume the walk from the new cell.

Each newly visited cell connects to the existing maze through one passage. The finished maze is connected and has exactly one route between any two logical cells.

## Build and run

Install a C++20 compiler, CMake 3.21 or newer, and [SFML 3.1](https://www.sfml-dev.org/download/sfml/3.1.0/). Use an SFML package built for your compiler and CPU architecture. The build looks for SFML's CMake package in the standard locations. If you extracted a standalone SDK, pass its root to CMake using `-DCMAKE_PREFIX_PATH`.

### Windows with Visual Studio

Run these commands from the directory containing this README in PowerShell. Change the SDK path to match your installation.

```powershell
$sfmlRoot = 'C:\SDKs\SFML-3.1.0'
cmake -S . -B build -A x64 "-DCMAKE_PREFIX_PATH=$sfmlRoot"
cmake --build build --config Release
$env:PATH = "$sfmlRoot\bin;$env:PATH"
.\build\Release\maze-generator.exe
```

### Linux or macOS with a single-configuration generator

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/maze-generator
```

## Source

| File | Role |
| --- | --- |
| `src/maze.cpp` | Generates the maze and reports changes to the grid. |
| `src/maze.hpp` | Defines the grid and the generation interface. |
| `src/main.cpp` | Draws the grid and handles SFML window events. |

See the [changelog](CHANGELOG.md) for project changes.
