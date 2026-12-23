#include <iostream>
#include <fstream>
#include "Position.h"
#include <string>
using namespace std;

#ifndef MAZE_H
#define MAZE_H

const int SIZE = 20; /* fixing the size of the maze to check if the imported maze conforms to the required size*/
const int NUM_TREASURES = 5;
const int NUM_ENEMIES = 3;


class Maze{
private:

    char grid[SIZE][SIZE];
    Position playerStart;
    Position enemyStarts[NUM_ENEMIES];
    void validate();

public:

    Maze();
    void load(const string& filename);
    Position getPlayerStart() const;
    Position getEnemyStart(int index);
    char getSymbol(int row,int col) const; /* const in the getter to make sure to not accidentaly change anything*/
    bool isInside(Position position) const;
    bool isWall(Position position);
    bool isTreasure(Position position);
    void removeTreasure(Position position);
    bool isExit(Position position) const;
    int countTreasures()const;

};

#endif /* MAZE_H */