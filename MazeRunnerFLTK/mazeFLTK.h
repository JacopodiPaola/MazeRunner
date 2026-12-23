#include <iostream>
#include <fstream>
using namespace std;



#ifndef MAZE_H
#define MAZE_H

const int SIZE = 20; /* fixing the size of the maze to check if the imported maze conforms to the required size*/

struct Position{

    int row;
    int col;
};

class Maze{
private:

    char grid[SIZE][SIZE];
    Position playerStart;
    void validate();

public:

    Maze();
    void load(const string& filename);
    void print() const;
    Position getPlayerStart() const;
    char getSymbol(int row, int col);
    bool isInside(Position position);
    bool isWall(Position position);
};

#endif 