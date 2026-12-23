#include "Player.h"

Player::Player() {
    position.row = 0;
    position.col = 0;
    lives = START_LIVES;
    score = 0;
    treasures = 0;
}

Position Player::getPosition() const { /* get position calls the Position header that stores the coordinates*/
    return position;  
}

void Player::setPosition(Position position) { /* when calling the function we reset the position by assigning the position we pass as argument of the function*/
    this->position = position; /* this to make sure the compiler knows which variable we are refering too*/
}

int Player::getLives() const{
    return lives;
}

void Player::loseLife(){
    lives--;
}

void Player::collectTreasure(){
    treasures++;
    score += TREASURE_POINTS;
}

int Player::getScore() const{
    return score;
}

int Player::getTreasures() const{
    return treasures;
}


