// M. Usman (26-CS-211)
#pragma once

#include <iostream>
#include <string>

using namespace std;

const int ROWS = 6;
const int COLS = 6;
const int MAX_MOVES = 18;
const int TOTAL_ITEMS = 5;

struct Treasure {
    char symbol;
    int points;
    int row;
    int col;
    bool found;
};

struct Player {
    int row;
    int col;
    int score;
    int movesUsed;
    int itemsCollected;
};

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

            cin.clear();
            string bad;
            cin >> bad;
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
