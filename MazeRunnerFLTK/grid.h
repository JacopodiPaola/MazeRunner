#pragma once

#include <iostream>
#include <fstream>
#include <FL/Fl_Box.H>
#include "block.h"
#include "mazeFLTK.h"

class Grid : public Fl_Box {
public:
    Grid(int x, int y, const Maze& maze)
        : Fl_Box(x, y, SIZE, SIZE) {
        box(FL_FLAT_BOX);
        color(FL_GRAY);
        createGrid(maze);
    }

private:
    Block* blocks[SIZE][SIZE];

    void createGrid(const Maze& maze) {
        for (int row = 0; row < SIZE; row++) {
            for (int col = 0; col < SIZE; col++) {
                int blockX = x() + col * BLOCK_SIZE;
                int blockY = y() + row * BLOCK_SIZE;
                blocks[row][col] = new Block(blockX, blockY, maze.getSymbol(row, col));
                blocks[row][col]->show();
            }
        }
    }
};