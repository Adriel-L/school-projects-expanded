/*****************************************
** File:    MageTower.cpp
** Project: CMSC 202 Project 4
** Author:  Adriel Lowe Nono
** Date:    4/16/26
** Section: 35
** E-mail:  aloweno1@umbc.edu
**
** This file contains the implementation of the MageTower class,
** which is a derived class of Tower. It attacks all enemies at
** its location twice using an arcane bolt and an echo effect.
*****************************************/

#include "MageTower.h"

// Default constructor
MageTower::MageTower() : Tower("mage", 1, 0) {}

// Parameterized constructor
MageTower::MageTower(string type, int damage, int location)
    : Tower(type, damage, location) {}

// Destructor
MageTower::~MageTower() {}

// Attack - hits every living enemy at this location TWICE
// First pass: arcane bolt; second pass: arcane echo
int MageTower::Attack(vector<Enemy*> enemies) {
    int gold = 0;
    bool hastargets = false;

    // Check if there are any valid targets at this location
    for (int i = 0; i < (int)enemies.size(); i++) {
        if (enemies[i]->GetHealth() > 0 &&
            enemies[i]->GetLocation() == GetLocation()) {
            hastargets = true;
            break;
        }
    }

    if (!hastargets) return 0;

    // --- First pass: arcane bolt ---
    cout << "The Mage Tower launches an arcane bolt!" << endl;
    for (int i = 0; i < (int)enemies.size(); i++) {
        if (enemies[i]->GetHealth() > 0 &&
            enemies[i]->GetLocation() == GetLocation()) {
            gold += enemies[i]->TakeDamage(GetDamage());
        }
    }

    // --- Second pass: arcane echo ---
    cout << "The arcane energy echoes back!" << endl;
    for (int i = 0; i < (int)enemies.size(); i++) {
        if (enemies[i]->GetHealth() > 0 &&
            enemies[i]->GetLocation() == GetLocation()) {
            gold += enemies[i]->TakeDamage(GetDamage());
        }
    }

    return gold;
}