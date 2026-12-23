#ifndef GAME_H
#define GAME_H

#include "Maze.h"
#include "Player.h"
#include "Enemy.h"




class Game{
    private:
        Maze maze;
        Player player;
        Enemy enemies[NUM_ENEMIES];
        string message; /* turn recap*/
        int turns;
        bool won;
        Position nextPosition(char direction);
        bool movePlayer(char direction);
        void collectTreasure();
        bool isEnemyAt(Position position) const;
        bool canEnemyMoveTo(Position position);
        void moveEnemy(Enemy& enemy);
        void checkCollision();
        
    public:
        void load(const string& filename);
        bool playTurn(char direction);
        char getSymbol(int row, int col) const;
        Player& getPlayer();
        string getMessage();
        bool isOver()const;
        void checkExit();
        int getTurns() const;
        int getTreasuresLeft() const;
        bool hasWon() const;
        void writeSummary(std::ostream& out, const std::string& mode) const;
        Position getPlayerPosition() const;
        char getTerrainSymbol(int row, int col) const;
        bool isEnemyAtForAI(Position position) const;
        Game();
};

#endif