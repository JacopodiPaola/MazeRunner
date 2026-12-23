APP = build-game/MazeRunnerFLTKGame

.PHONY: all run clean

all:
	cmake -S . -B build-game
	cmake --build build-game

run: all
	@printf "Maze file path: "; \
	read -r maze_file; \
	./$(APP) "$$maze_file"

clean:
	cmake --build build-game --target clean
