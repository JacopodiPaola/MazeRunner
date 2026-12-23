
#include "block.h"

Block::Block(int x, int y, char symbol): Fl_Box(x, y, BLOCK_SIZE, BLOCK_SIZE){
    
    this->symbol = symbol;
    this->box(FL_FLAT_BOX);


    if (symbol == '#'){
        this->color(fl_rgb_color(60,60,60));
    }
        else if (symbol == 'P'){
            this->color(fl_rgb_color(40,90,170));
            this->labelcolor(FL_WHITE);
            this->label("Player");
    }
        else if (symbol == 'T'){
            this->color(fl_rgb_color(255, 216, 0));
            this->label("Treasure");
    }   
        else if (symbol == 'E'){
            this->color(fl_rgb_color(196, 30, 30));
            this->label("Enemy"); 
    }    
        else if (symbol == 'X'){
            this->color(fl_rgb_color(34, 230, 35));
            this->label("Exit");
    }   
        else {
            this->color(FL_WHITE);
    }
}