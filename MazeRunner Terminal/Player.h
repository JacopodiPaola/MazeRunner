#ifndef PLAYER_H
#define PLAYER_H
#include "Position.h"

const int START_LIVES = 3;
const int TREASURE_POINTS = 10;

class Player{
    private:
        Position position;
        int lives;
        int score;
        int treasures;
    public:
        Player();
        Position getPosition() const; 
        void setPosition(Position position);
        int getLives() const;
        int getScore() const;
        int getTreasures() const;
        void loseLife();
        void collectTreasure();
    };

#endif