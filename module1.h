#pragma once
// Module 1 - Screen
// Member 1: M. Usman (26-CS-211)
// Functions: showMenu, displayCampus

#include <iostream>
#include <string>

using namespace std;

const int ROWS = 6;
const int COLS = 6;
const int MAX_MOVES = 18;
const int TOTAL_ITEMS = 5;

// One treasure on the campus
struct Treasure {
    char symbol;   // letter shown on the map
    int points;    // points for this treasure
    int row;       // row on the map
    int col;       // column on the map
    bool found;    // true if the player collected it
};

// The player
struct Player {
    int row;            // current row
    int col;            // current column
    int score;          // total points
    int movesUsed;      // moves used so far
    int itemsCollected; // treasures collected so far
};

// Show the main menu and return the choice (1-4)
// A wrong choice shows an invalid message and asks again.
int showMenu() {
    int choice = 0;
    while (true) {
        cout << "\n===== CAMPUS TREASURE HUNT =====\n";
        cout << "1. Play Game\n";
        cout << "2. Help\n";
        cout << "3. Best Scores\n";
        cout << "4. Exit\n";
        cout << "Enter your choice (1-4): ";
        if (!(cin >> choice)) {
            // input ended or was not a number
            cin.clear();
            string bad;
            cin >> bad; // throw away the bad input
            if (cin.eof()) {
                return 4;
            }
            cout << "Invalid choice! Please enter a number from 1 to 4.\n";
            continue;
        }
        if (choice >= 1 && choice <= 4) {
            return choice;
        }
        cout << "Invalid choice! Please enter a number from 1 to 4.\n";
    }
}

// Show the 6x6 campus map, score and moves left
void displayCampus(char campus[ROWS][COLS], Player p) {
    cout << "\nScore: " << p.score;
    cout << "   Moves left: " << (MAX_MOVES - p.movesUsed);
    cout << "   Treasures: " << p.itemsCollected << "/" << TOTAL_ITEMS << "\n";
    cout << "    0 1 2 3 4 5\n";
    for (int r = 0; r < ROWS; r++) {
        cout << r << " | ";
        for (int c = 0; c < COLS; c++) {
            if (r == p.row && c == p.col) {
                cout << "P ";
            } else {
                cout << campus[r][c] << " ";
            }
        }
        cout << "|\n";
    }
}
