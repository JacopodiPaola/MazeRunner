
#include "Maze.h"


void Maze::load(const string& filename){
    ifstream file(filename); /* make an instance */

    if (!file) {
        throw string("The maze file is not accessible"); /* check if the file can be opened and handle the error */
    }

    int row = 0;
    string line;

    while (getline(file, line)){ /* read the file line by line by cheking the row and copying it into the grid*/
        
        
        if (row == SIZE){ /* check if we already have 20 rows*/
            throw string("Too many rows");
        }

        int length = line.size();

        if (length >0 && line[length -1] == '\r'){ /* we check if the length if the row exists (>0) and if the 21st character is '\r' we access it by indexing the length of the line with length -1 ( in this case 21-1 = 20, so index 20 is our '\r' character)*/
            length = length -1;
        }

        if (length != SIZE) {
            throw string("A row of the maze does not have 20 columns"); /* if one row does not meet the length required it means that the maze misses n rows (where n = SIZE-length(row))*/
        }

        for (int col = 0; col < SIZE; col++){ /* every time we go through a row we add columns equal to SIZE to our array to keep the shape right*/
            grid[row][col] = line[col];
        }

        row++; 
    }
    if (row != SIZE){
        throw string("The maze does not have 20 rows"); /* same check we did before but for the rows this time */
    }
        validate(); /* check the number of rows */

    grid[playerStart.row][playerStart.col] = '.';
    for (int i = 0; i < NUM_ENEMIES; i++){
        grid[enemyStarts[i].row][enemyStarts[i].col] = '.';
    }
}


bool Maze::isInside(Position position) const{
        return position.row >= 0 && position.row < SIZE && position.col >= 0 && position.col < SIZE; /* we check id the row coordinate and the column coordinate are positive (so accetable) and in the limits of the matrix (still smaller than 20)*/
}


bool Maze::isWall(Position position){
        return grid[position.row][position.col] == '#'; /* checks if the current position is a wall by accessing the index in our matrix*/
    }


char Maze::getSymbol(int row, int col) const{
        return grid[row][col];  /* we pass coordinates and we check what symbol it represents in the maze. We don't pass Position because we might need to know a neighboring cell and not the one in which we are now (mainly for the agent implementation)*/
}


void Maze::validate(){
    int players = 0; /* initialisation of all our variables*/
    int treasures = 0;
    int enemies = 0;
    int exits = 0;

    for (int r = 0; r < SIZE; r++){

        for (int c = 0; c <SIZE; c++){

            char symbol = grid[r][c];

            if (symbol == 'P'){
                players ++;
                playerStart.row = r;
                playerStart.col = c;
            }
              else if (symbol == 'T'){
                treasures ++;
            }
              else if (symbol == 'E'){
                if (enemies < NUM_ENEMIES){
                    enemyStarts[enemies].row = r;
                    enemyStarts[enemies].col = c;
                }
                enemies ++;
            }
              else if (symbol == 'X'){
                exits ++;
            }
                else if (symbol != '#' && symbol != '.' && symbol != ' '){
                    throw string("Unknown symbol in the file");
                } 
        }
    }

    if (players != 1 || treasures != 5 || enemies != 3 || exits != 1){ /* check for the requirements */
        throw string("The maze needs exactly 1 player, 5 treasures, 3 enemies and 1 exit");
    }
}


Maze::Maze(){
    playerStart.row = 0;
    playerStart.col = 0; /* initializing the starting position*/
}


Position Maze::getPlayerStart() const {
    return playerStart; 
}

Position Maze::getEnemyStart(int index){
    return enemyStarts[index]; 
}


bool Maze::isTreasure(Position position){
    return grid[position.row][position.col] == 'T';
}

void Maze::removeTreasure(Position position){
    grid[position.row][position.col] = '.';
}

bool Maze::isExit(Position position) const{
    return isInside(position) && grid[position.row][position.col] == 'X';
}

int Maze::countTreasures() const{
    int count = 0;
    for (int row = 0; row < SIZE; row++){
        for (int col = 0; col < SIZE; col++){
            if (grid[row][col]=='T'){
                count++;
            }
        }
    }
    return count;
}