// Zulqarnain Ahmed (26-CS-115)
#pragma once

#include "module1.h"
#include <fstream>

void collectItem(Player &p, char campus[ROWS][COLS], Treasure treasures[TOTAL_ITEMS], int *score) {
    char cell = campus[p.row][p.col];
    for (int i = 0; i < TOTAL_ITEMS; i++) {
        if (treasures[i].symbol == cell && !treasures[i].found) {
            treasures[i].found = true;
            *score = *score + treasures[i].points;
            p.score = *score;
            p.itemsCollected++;
            campus[p.row][p.col] = '.';
            cout << "You found a treasure! +" << treasures[i].points << " points.\n";
            return;
        }
    }
}

void saveBestScore(string name, Player p) {
    ofstream file("bestScores.txt", ios::app);
    if (!file) {
        cout << "Could not open bestScores.txt to save the score.\n";
        return;
    }
    file << name << " " << p.score << " " << p.movesUsed << " " << p.itemsCollected << "\n";
    file.close();
    cout << "Score saved!\n";
}

void loadBestScores() {
    ifstream file("bestScores.txt");
    if (!file) {
        cout << "No best scores yet. Play a game first!\n";
        return;
    }
    cout << "\n===== BEST SCORES =====\n";
    cout << "Name  Score  Moves  Treasures\n";
    string name;
    int score = 0;
    int moves = 0;
    int items = 0;
    bool anyScore = false;
    while (file >> name >> score >> moves >> items) {
        cout << name << "  " << score << "  " << moves << "  " << items << "\n";
        anyScore = true;
    }
    if (!anyScore) {
        cout << "No best scores yet. Play a game first!\n";
    }
}
