/*****************************************
** File:    Artillery.cpp
** Project: CMSC 202 Project 4
** Author:  Adriel Lowe Nono
** Date:    4/16/26
** Section: 35
** E-mail:  aloweno1@umbc.edu
**
** This file contains the implementation of the Artillery class,
** which is a derived class of Tower. It deals area damage to all
** enemies at its location with a single attack.
*****************************************/

#include "Artillery.h"

// Default constructor
Artillery::Artillery() : Tower("artillery", 1, 0) {}

// Parameterized constructor
Artillery::Artillery(string type, int damage, int location)
    : Tower(type, damage, location) {}

// Destructor
Artillery::~Artillery() {}

// Attack - launches a boulder and damages ALL living enemies at this location
int Artillery::Attack(vector<Enemy*> enemies) {
    int gold = 0;
    bool fired = false;

    for (int i = 0; i < (int)enemies.size(); i++) {
        if (enemies[i]->GetHealth() > 0 &&
            enemies[i]->GetLocation() == GetLocation()) {

            // Print the launch message only once (before the first hit)
            if (!fired) {
                cout << "The Artillery Tower launches a boulder! BOOM!" << endl;
                fired = true;
            }
            gold += enemies[i]->TakeDamage(GetDamage());
        }
    }

    return gold;
}