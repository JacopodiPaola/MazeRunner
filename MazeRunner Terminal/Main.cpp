#include <iostream>
#include <fstream>
#include "Maze.h"
#include "Game.h"
#include "AI.h"
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <thread>
using namespace std;


namespace Color{
    const string PLAYER = "\033[1;34m" ;
    const string ENEMY = "\033[1;31m" ;
    const string TREASURE = "\033[1;33m" ;
    const string EXIT = "\033[1;32m" ;
    const string RESET = "\033[0m" ;
}


void clearScreen() {
    cout << "\033[2J\033[H" << flush; /* shows in the terminal just the current state (it's just the level of the terminal all the versions are printed)*/
}

void printGame(const Game& game){

    for (int r = 0; r< SIZE; r++){
        for (int c = 0; c < SIZE; c++ ){
            char symbol = game.getSymbol(r, c);
            if (symbol == 'P') {
                cout << Color::PLAYER << symbol << Color::RESET;
            } else if (symbol == 'E') {
                cout << Color::ENEMY << symbol << Color::RESET;
            } else if (symbol == 'T') {
                cout << Color::TREASURE << symbol << Color::RESET;
            } else if (symbol == 'X') {
                cout << Color::EXIT << symbol << Color::RESET;
            } else {
                cout << symbol;
            }
        }   
        cout << endl;
    }

}


void printStatus(Game& game){
    Player& player = game.getPlayer();
    cout << "Score: " << player.getScore() << " | Lives: " << player.getLives() << " | Treasures: " << player.getTreasures() << "/" << NUM_TREASURES << endl;
    if (game.getMessage() != "" ){
        cout << game.getMessage() << endl;
    }
}

int main() {
    srand(time(0)); /* randomised choice for the enemy movement*/

    string filename;
    cout<< "Maze file: ";
    cin >> filename;

    Game game;

    try {
        game.load(filename);
    }
    catch (string message){ /* here we catch every error possibility we initialised previously with throw*/
        cerr<< "Invalid maze: " << message << endl;
        return 1;
    }

    string mode;
    while (mode != "human" && mode != "ai") {
        cout << "Choose mode (human/ai): ";
        cin >> mode;

        if (mode != "human" && mode != "ai") {
            cout << "Please enter human or ai.\n";
        }
    }

    string summaryMode = (mode == "ai") ? "AI" : "Human";
    AI ai;
    
    printGame(game);
    printStatus(game);
    
    string input;

while (!game.isOver()) {
    char move;

    if (mode == "human") {
        cout << "Move (w/a/s/d, q to quit): ";

        if (!(cin >> input) || input == "q") {
            break;
        }

        if (input.size() != 1) {
            cout << "Invalid move, you stay where you are.\n";
            continue;
        }

        move = input[0];
    } else {
        move = ai.nextMove(game);

        if (move == '\0') {
            cout << "AI could not find a route.\n";
            break;
        }

        cout << "AI moves: " << move << '\n';
    }

    game.playTurn(move);

    clearScreen();
    printGame(game);
    printStatus(game);
    if (mode == "ai") {
    cout << "AI moved: " << move << '\n' << flush;
    this_thread::sleep_for(chrono::milliseconds(500));
}

    if (game.isOver()) {
        if (game.getPlayer().getLives() <= 0) {
            cout << "No lives left. Game over!\n";
        } else {
            cout << "You collected all treasures and escaped. You win!\n";
        }
    }
}

        game.writeSummary(cout, summaryMode);

        ofstream file("last_run.txt"); /* saves the last run */

    if (!file) {
        cerr << "Could not write last_run.txt" << endl;
    } 
    else {
        game.writeSummary(file, summaryMode);
    }
}
