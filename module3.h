#pragma once
// Module 3 - Own rules
// Member 3: M. Muqtada Ahmed (26-CS-075)
// Functions: checkTrap, checkWin

#include "module1.h"

// Check if the player stepped on a trap (Locked Door)
// A trap takes away 10 points. A trap works only one time.
void checkTrap(Player &p, char campus[ROWS][COLS]) {
    if (campus[p.row][p.col] == 'X') {
        p.score = p.score - 10;
        campus[p.row][p.col] = '.'; // trap is used, it will not hit again
        cout << "Oh no! Locked Door trap! -10 points.\n";
    }
}

// Return true if the player collected all 5 treasures in time
bool checkWin(Player p) {
    if (p.itemsCollected == TOTAL_ITEMS && p.movesUsed <= MAX_MOVES) {
        return true;
    }
    return false;
}
