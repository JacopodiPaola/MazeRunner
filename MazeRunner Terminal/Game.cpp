#include "Game.h"
#include <cstdlib>
using namespace std;


void Game::load(const string& filename){
    maze.load(filename);
    player.setPosition(maze.getPlayerStart());
    turns = 0; /* initialise the turns and the won variable when I load the maze. We need this on top of the constructor so if we load another maze Game doesn't keep a previous win */
    won = false;
    for (int i = 0; i < NUM_ENEMIES; i++){
        enemies[i].setPosition(maze.getEnemyStart(i));
    }
    message = "";
}

Position Game::nextPosition(char direction){
    Position next = player.getPosition();
    if (direction == 'w' || direction == 'W') {
        next.row--;
    } else if (direction == 'a' || direction == 'A') {
        next.col--;
    } else if (direction == 's' || direction == 'S') {
        next.row++;
    } else if (direction == 'd' || direction == 'D') {
        next.col++;
    }   
    return next;
}


bool Game::movePlayer(char direction) {
    Position current = player.getPosition();
    Position next = nextPosition(direction);

    if (next.row == current.row && next.col == current.col) { /* if the coordinates did not change we return false*/
        return false;
    }
    if (!maze.isInside(next) || maze.isWall(next)) { /* if th player would land not inside the maze or on a wall  we return false*/
        return false;
    }
    player.setPosition(next);
    return true;
}


void Game::collectTreasure(){
    Position position = player.getPosition();
    if (maze.isTreasure(position)){
        maze.removeTreasure(position);
        player.collectTreasure();
        message = "Treasure collected! +10 points";
    }
}

void Game::checkCollision(){
    if (isEnemyAt(player.getPosition())){
        player.loseLife();
        player.setPosition(maze.getPlayerStart());
        message = "you're hit by an enemy! You lose a life and return to the starting point.";
    }
}


bool Game::isEnemyAt(Position position) const{
    for (int i = 0; i < NUM_ENEMIES; i++){
        Position enemy = enemies[i].getPosition();
        if (enemy.row == position.row && enemy.col == position.col){
            return true;
        }
    }
    return false;
}

bool Game::canEnemyMoveTo(Position position){
    if (!maze.isInside(position) || maze.isWall(position)){
        return false;
    }
    Position start = maze.getPlayerStart();
    if (position.row == start.row && position.col == start.col){
        return false;
    }
    return !isEnemyAt(position);
}


void Game::moveEnemy(Enemy& enemy){
    int rowSteps[4] = {-1, 1, 0, 0};
    int colSteps[4] = {0, 0, -1, 1};
    Position option[4];
    int count = 0;

    for (int i = 0; i < 4; i++){
        Position next = enemy.getPosition();
        next.row += rowSteps[i];
        next.col += colSteps[i];
        if (canEnemyMoveTo(next)){
            option[count] = next;
            count++;
        }
    }
    if (count > 0){
        enemy.setPosition(option[rand() % count]);
    }
}

char Game::getSymbol(int row, int col) const{
    Position position = player.getPosition();
    if (row == position.row && col == position.col){
        return 'P';
    }

    Position here = { row, col };

    if (isEnemyAt(here)){
        return 'E';
    }
    return maze.getSymbol(row, col);
}

bool Game::playTurn(char direction){
    if (isOver()) {
        return false;
    }

    message = "";

    if (!movePlayer(direction)) {
        message = "Invalid move, you stay where you are.";
        
        return false;
    }

    collectTreasure();
    checkCollision();
    checkExit();
    turns++;
    

    if (isOver()) {
        return true;
    }

    for (int i = 0; i < NUM_ENEMIES; i++) {
        moveEnemy(enemies[i]);
        checkCollision();

        if (isOver()) {
            break;
        }
    }

    return true;
}

Player& Game::getPlayer(){
    return player;
}

string Game::getMessage(){
    return message;
}

bool Game::isOver() const{    
    return won || player.getLives() <= 0;
}



Game::Game(): turns(0), won(false){} /* create the constructor*/

void Game::checkExit() {
    Position position = player.getPosition();
    if (!maze.isExit(position)) {
        return;
    }

    if (maze.countTreasures() == 0) {
        won = true;
        message = "You reached the exit with all treasures!";
    } else {
        message = "Collect all 5 treasures before reaching the exit.";
    }
}


int Game::getTurns() const {
    return turns;
}

int Game::getTreasuresLeft() const {
    return maze.countTreasures();
}

bool Game::hasWon() const {
    return won;
}

Position Game::getPlayerPosition() const{
    return player.getPosition();
}

char Game::getTerrainSymbol(int row, int col) const{ /* this getter matters because we need to get the tile underneath the symbol not the symbol itself*/
    return maze.getSymbol(row, col);
}

bool Game::isEnemyAtForAI(Position position) const{
    return isEnemyAt(position);
}

void Game::writeSummary(ostream& out, const string& mode) const { /* ostream& out prints the summary into a file, string& mode just tells the label to print (Human or AI)*/
    std::string result = "STOPPED"; /* initialised as stopped if the player doesn't finish the game*/
    if (won) {
        result = "WIN";
    } else if (player.getLives() <= 0) {
        result = "LOSE";
    }

    out << "GAME OVER\n\n";
    out << "Mode: " << mode << '\n';
    out << "Result: " << result << "\n\n";
    out << "Score: " << player.getScore() << '\n';
    out << "Treasures collected: " << player.getTreasures() << "/" << NUM_TREASURES << '\n';
    out << "Lives remaining: " << player.getLives() << '\n';
    out << "Turns: " << turns << '\n';
}