#pragma once
// Module 2 - Player and turns
// Member 2: Azmat Ali Khan (26-CS-059)
// Function: movePlayer

#include "module1.h"

// Move the player with W (up), A (left), S (down), D (right)
// A move outside the campus is not allowed and does not count.
void movePlayer(Player &p, char move) {
    int newRow = p.row;
    int newCol = p.col;

    if (move == 'W' || move == 'w') {
        newRow = p.row - 1;
    } else if (move == 'S' || move == 's') {
        newRow = p.row + 1;
    } else if (move == 'A' || move == 'a') {
        newCol = p.col - 1;
    } else if (move == 'D' || move == 'd') {
        newCol = p.col + 1;
    } else {
        cout << "Invalid move! Use W, A, S or D.\n";
        return;
    }

    if (newRow < 0 || newRow >= ROWS || newCol < 0 || newCol >= COLS) {
        cout << "You cannot move outside the campus! Move not counted.\n";
        return;
    }

    p.row = newRow;
    p.col = newCol;
    p.movesUsed++;
}
