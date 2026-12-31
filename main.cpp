// Muhammad Tayyab (26-CS-063)
#include "module1.h"
#include "module2.h"
#include "module3.h"
#include "module4.h"

int giveHint(Player p, Treasure treasures[TOTAL_ITEMS], int movesUsed, int &hintsUsed) {
    if (movesUsed < 6) {
        cout << "Hint is available after 6 moves. You used " << movesUsed << " moves.\n";
        return -1;
    }
    if (hintsUsed >= 2) {
        cout << "No hints left. You already used 2 hints.\n";
        return -1;
    }
    int bestRow = -1;
    int bestDistance = 100;
    for (int i = 0; i < TOTAL_ITEMS; i++) {
        if (!treasures[i].found) {
            int rowDiff = treasures[i].row - p.row;
            if (rowDiff < 0) {
                rowDiff = -rowDiff;
            }
            int colDiff = treasures[i].col - p.col;
            if (colDiff < 0) {
                colDiff = -colDiff;
            }
            int distance = rowDiff + colDiff;
            if (distance < bestDistance) {
                bestDistance = distance;
                bestRow = treasures[i].row;
            }
        }
    }
    if (bestRow == -1) {
        cout << "No treasure left to find!\n";
        return -1;
    }
    hintsUsed++;
    cout << "Hint: the nearest treasure is in row " << bestRow << ".\n";
    return bestRow;
}

int main() {

    Treasure treasures[TOTAL_ITEMS] = {
        {'L', 15, 0, 4, false},
        {'K', 20, 1, 2, false},
        {'C', 25, 3, 5, false},
        {'I', 30, 4, 1, false},
        {'T', 40, 5, 3, false}
    };

    int choice = 0;
    while (true) {
        choice = showMenu();

        if (choice == 4) {
            cout << "Thanks for playing Campus Treasure Hunt!\n";
            break;
        }

        if (choice == 2) {
            cout << "\n===== HELP =====\n";
            cout << "Find all 5 treasures on the campus in 18 moves.\n";
            cout << "L = Lost Library Book (15)   K = Lab Key (20)\n";
            cout << "C = Canteen Coupon (25)      I = ID Card (30)\n";
            cout << "T = Golden Trophy (40)       X = Locked Door trap (-10)\n";
            cout << "Move with W (up), A (left), S (down), D (right).\n";
            cout << "Press H for a hint (after 6 moves, maximum 2 hints).\n";
            cout << "Press Q to quit the game.\n";
            cout << "A move outside the campus does not count.\n";
            continue;
        }

        if (choice == 3) {
            loadBestScores();
            continue;
        }

        char campus[ROWS][COLS];
        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                campus[r][c] = '.';
            }
        }
        for (int i = 0; i < TOTAL_ITEMS; i++) {
            treasures[i].found = false;
            campus[treasures[i].row][treasures[i].col] = treasures[i].symbol;
        }
        campus[2][4] = 'X';
        campus[4][4] = 'X';

        Player p;
        p.row = 0;
        p.col = 0;
        p.score = 0;
        p.movesUsed = 0;
        p.itemsCollected = 0;
        int hintsUsed = 0;

        cout << "\nGame started! You are P at (0,0). Good luck!\n";

        char move = ' ';
        bool gameOver = false;
        while (!gameOver) {
            displayCampus(campus, p);
            cout << "Enter move (W/A/S/D), H for hint, Q to quit: ";
            if (!(cin >> move)) {
                break;
            }

            if (move == 'Q' || move == 'q') {
                cout << "You quit the game. Final score: " << p.score << "\n";
                gameOver = true;
                continue;
            }

            if (move == 'H' || move == 'h') {
                giveHint(p, treasures, p.movesUsed, hintsUsed);
                continue;
            }

            movePlayer(p, move);
            collectItem(p, campus, treasures, &p.score);
            checkTrap(p, campus);

            if (checkWin(p)) {
                displayCampus(campus, p);
                cout << "\nYou win! You found all 5 treasures in " << p.movesUsed << " moves.\n";
                cout << "Final score: " << p.score << "\n";
                cout << "Enter your name to save your score: ";
                string name;
                if (cin >> name) {
                    saveBestScore(name, p);
                }
                gameOver = true;
                continue;
            }

            if (p.movesUsed >= MAX_MOVES) {
                displayCampus(campus, p);
                cout << "\nGame over! 18 moves are finished and treasures are left.\n";
                cout << "Final score: " << p.score << "\n";
                cout << "Enter your name to save your score: ";
                string name;
                if (cin >> name) {
                    saveBestScore(name, p);
                }
                gameOver = true;
                continue;
            }
        }
    }

    return 0;
}
