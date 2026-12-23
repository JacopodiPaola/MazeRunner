#ifndef ENEMY_H
#define ENEMY_H

#include "Position.h"

class Enemy{
    private:
        Position position;
    public:
        Enemy();
        Position getPosition() const;
        void setPosition(Position position);
};

#endif