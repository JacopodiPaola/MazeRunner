CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
OBJS = Main.o Enemy.o Game.o Maze.o Player.o AI.o

MazeRunner: $(OBJS)
	$(CXX) $(CXXFLAGS) -o MazeRunner $(OBJS)

Main.o: Main.cpp Game.h Maze.h Player.h Enemy.h Position.h AI.h
	$(CXX) $(CXXFLAGS) -c Main.cpp -o Main.o

Enemy.o: Enemy.cpp Enemy.h Position.h
	$(CXX) $(CXXFLAGS) -c Enemy.cpp -o Enemy.o

Game.o: Game.cpp Game.h Maze.h Player.h Enemy.h Position.h
	$(CXX) $(CXXFLAGS) -c Game.cpp -o Game.o

Maze.o: Maze.cpp Maze.h Position.h
	$(CXX) $(CXXFLAGS) -c Maze.cpp -o Maze.o

Player.o: Player.cpp Player.h Position.h
	$(CXX) $(CXXFLAGS) -c Player.cpp -o Player.o

AI.o: AI.cpp AI.h Game.h Maze.h Player.h Enemy.h Position.h
	$(CXX) $(CXXFLAGS) -c AI.cpp -o AI.o

run: MazeRunner
	./MazeRunner

clean:
	rm -f $(OBJS) MazeRunner

.PHONY: run clean
#every .cpp becomes a .o file which is a file that has compiled the body and every header that the body inherits 

#cd "$HOME/Desktop/cpp project/MazeRunner Terminal"
#make
#make run