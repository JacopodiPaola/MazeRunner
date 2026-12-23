#ifndef AI_H
#define AI_H
#include "Game.h"

class AI{
    public:
        char nextMove(const Game& game) const;
};

#endif