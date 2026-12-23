#include "AI.h"
#include <climits>
#include <queue>
#include <vector>

using namespace std;

namespace {
    const int CELL_COUNT = SIZE * SIZE;
    const int MASK_COUNT = 1 << NUM_TREASURES;

    struct Node{
        int cell;
        int mask;
        int cost;
        int estimate;
        char firstMove;
    };

    struct LaterNode{
        bool operator() (const Node& a, const Node& b) const{
            return a.estimate > b.estimate;
        }
    };

    int manhattanDistance(Position a, Position b){
        int rowDistance = a.row - b.row;
        int colDistance = a.col - b.col;

        if (rowDistance < 0) rowDistance = -rowDistance;
        if (colDistance < 0) colDistance = -colDistance;

        return rowDistance +  colDistance;

    }

    int heuristic(Position current, int mask, const vector<Position>& treasures, Position exitPosition){
        vector<Position> points;
        points.push_back(current);


        for (int i = 0; i < static_cast<int>(treasures.size()); ++i){
            if ((mask & (1 << i)) == 0){
                points.push_back(treasures[i]);
            }
        }

        points.push_back(exitPosition);

        vector<int> best(points.size(), INT_MAX);
        vector<int> used(points.size(), false);
        best[0] = 0;

        int total = 0;

        for (int count = 0; count < static_cast<int>(points.size()); ++count){
            int next = -1;

            for (int i = 0; i < static_cast<int>(points.size()); ++i) {
                if (!used[i] && (next == -1 || best[i] < best[next])) {
                    next = i;
    
                }
             }   

             used[next] = true;
             total += best[next];

             for (int i = 0; i < static_cast<int>(points.size()); ++i){
                if (!used[i]){
                    int distance = manhattanDistance(points[next], points[i]);
                    if (distance < best[i]){
                        best[i] = distance;
                    }
                }
             }
        }

        return total;
    } 
}

char AI::nextMove(const Game& game) const{
    vector<Position> treasures;
    Position exitPosition = {-1, -1};

    int treasureAt[SIZE][SIZE];
    for (int row = 0; row < SIZE; ++row) {
        for (int col = 0; col < SIZE; ++col){
            treasureAt[row][col] = -1;

            char tile = game.getTerrainSymbol(row, col);
            if (tile == 'T'){
                Position treasure = {row, col};
                treasureAt[row][col] = static_cast<int>(treasures.size());
                treasures.push_back(treasure);
            }
            else if (tile == 'X'){
                exitPosition = {row, col};
            }
        }
   }
   if (exitPosition.row == -1){
    return'\0';
}

Position start = game.getPlayerPosition();

const int dr[4] = {-1, 0, 1, 0};
const int dc[4] = {0, -1, 0, 1};
const char direction[4] = {'w', 'a', 's', 'd'};

const int stateCount = CELL_COUNT * MASK_COUNT;
vector<int> bestCost(stateCount, INT_MAX);
priority_queue<Node, vector<Node>, LaterNode> open;

int startCell = start.row * SIZE + start.col;
int startKey = startCell;

bestCost[startKey] = 0;
open.push({startCell, 0, 0, heuristic(start, 0, treasures, exitPosition), '\0'});

const int allTreasuresMask = (1 << treasures.size()) -1 ;

while (!open.empty()){
    Node current = open.top();
    open.pop();

    int currentKey = current.mask * CELL_COUNT + current.cell;
    if (current.cost != bestCost[currentKey]){
        continue;
    }

    Position position = {current.cell / SIZE, current.cell % SIZE};

    if (position.row == exitPosition.row && position.col == exitPosition.col && current.mask == allTreasuresMask){
        return current.firstMove;
    }

    for (int d = 0; d < 4; ++d) {
    Position next = {
        position.row + dr[d],
        position.col + dc[d]
    };

    if (next.row < 0 || next.row >= SIZE ||
        next.col < 0 || next.col >= SIZE) {
        continue;
    }

    if (game.getTerrainSymbol(next.row, next.col) == '#') {
        continue;
    }


    int nextMask = current.mask;
    int treasureIndex = treasureAt[next.row][next.col];

    if (treasureIndex != -1) {
        nextMask |= (1 << treasureIndex);
    }

    int nextCell = next.row * SIZE + next.col;
    int nextKey = nextMask * CELL_COUNT + nextCell;
    int stepCost = 1;

if (game.isEnemyAtForAI(next)) {
    stepCost += 20;
}

int nextCost = current.cost + stepCost;

    if (nextCost >= bestCost[nextKey]) {
        continue;
    }

    bestCost[nextKey] = nextCost;

    char firstMove = current.firstMove;
    if (firstMove == '\0') {
        firstMove = direction[d];
    }

    int estimate =
        nextCost + heuristic(next, nextMask, treasures, exitPosition);

    open.push({
        nextCell, nextMask, nextCost, estimate, firstMove
    });
}
}
return '\0';

}