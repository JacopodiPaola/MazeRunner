#ifndef BLOCK_H
#define BLOCK_H

#include <FL/Fl_Box.H>
#include <FL/Fl.H>

const int BLOCK_SIZE = 30;

class Block: public Fl_Box{
    private:
        char symbol;
    public:
        Block(int x, int y, char symbol);
};

#endif