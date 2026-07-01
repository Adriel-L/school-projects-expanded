/*****************************************
** File:    ArcherTower.cpp
** Project: CMSC 202 Project 4
** Author:  Adriel Lowe Nono
** Date:    4/16/26
** Section: 35
** E-mail:  aloweno1@umbc.edu
**
** This file contains the implementation of the ArcherTower class,
** which is a derived class of Tower. It attacks a single enemy
** at its location by firing one arrow at the first valid target.
*****************************************/

#include "ArcherTower.h"

// Default constructor
ArcherTower::ArcherTower() : Tower("archer", 1, 0) {}

// Parameterized constructor
ArcherTower::ArcherTower(string type, int damage, int location)
    : Tower(type, damage, location) {}

// Destructor
ArcherTower::~ArcherTower() {}

// Attack - fires one arrow at the FIRST living enemy at this location
int ArcherTower::Attack(vector<Enemy*> enemies) {
    int gold = 0;

    for (int i = 0; i < (int)enemies.size(); i++) {
        if (enemies[i]->GetHealth() > 0 &&
            enemies[i]->GetLocation() == GetLocation()) {

            cout << "The Archer Tower fires an arrow!" << endl;
            gold += enemies[i]->TakeDamage(GetDamage());
            break; // only hits the first matching enemy
        }
    }

    return gold;
}