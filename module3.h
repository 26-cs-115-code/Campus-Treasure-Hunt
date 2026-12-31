// M. Muqtada Ahmed (26-CS-075)
#pragma once

#include "module1.h"

void checkTrap(Player &p, char campus[ROWS][COLS]) {
    if (campus[p.row][p.col] == 'X') {
        p.score = p.score - 10;
        campus[p.row][p.col] = '.';
        cout << "Oh no! Locked Door trap! -10 points.\n";
    }
}

bool checkWin(Player p) {
    if (p.itemsCollected == TOTAL_ITEMS && p.movesUsed <= MAX_MOVES) {
        return true;
    }
    return false;
}
