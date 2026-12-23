# MazeRunner

MazeRunner is a C++ maze game with a terminal version and an FLTK graphical version. Both versions use the shared game logic in `MazeRunner Terminal`.

## Terminal version

Build and run it from the project root:

```sh
make -C "MazeRunner Terminal"
cd "MazeRunner Terminal"
./MazeRunner
```

The game asks for a maze file path, such as `maze.txt`, and then lets you choose human or AI play.

## FLTK version

Install FLTK with its CMake package files available to CMake, then build from the project root:

```sh
cmake -S MazeRunnerFLTK -B MazeRunnerFLTK/build-game
cmake --build MazeRunnerFLTK/build-game
```

Run the GUI with a maze file path:

```sh
./MazeRunnerFLTK/build-game/MazeRunnerFLTKGame "MazeRunner Terminal/maze.txt"
```
