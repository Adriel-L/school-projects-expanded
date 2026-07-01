/*****************************************
** File:    Orc.cpp
** Project: CMSC 202 Project 4
** Author:  Adriel Lowe Nono
** Date:    4/16/26
** Section: 35
** E-mail:  aloweno1@umbc.edu
**
** This file contains the implementation of the Orc class,
** which is a derived class of Enemy. It handles damage,
** health reduction, and tier updates based on remaining health.
*****************************************/

#include "Orc.h"

// Default constructor
Orc::Orc() : Enemy(1, 0), m_tier("Orc") {}

// Parameterized constructor
Orc::Orc(int health, int location) : Enemy(health, location) {
    UpdateTier();
}

// Destructor
Orc::~Orc() {}

// Returns current tier
string Orc::GetTier() {
    return m_tier;
}

// Updates tier based on health
void Orc::UpdateTier() {
    int hp = GetHealth();

    if (hp <= 1)
        m_tier = "Orc";
    else if (hp == 2)
        m_tier = "Strong Orc";
    else if (hp == 3)
        m_tier = "Orc Warrior";
    else if (hp == 4)
        m_tier = "Orc Captain";
    else if (hp == 5)
        m_tier = "Orc Knight";
    else
        m_tier = "Orc Lord";
}

// Applies damage and returns effective hits
int Orc::TakeDamage(int damage) {
    int currentHP = GetHealth();

    // Effective hits = minimum of damage or current health
    int effectiveHits = (damage < currentHP) ? damage : currentHP;

    string tierBefore = m_tier;

    // Apply damage
    int newHP = currentHP - damage;
    SetHealth(newHP);

    cout << "The " << tierBefore << " takes " << damage << " damage!" << endl;

    if (newHP <= 0) {
        cout << "The " << tierBefore << " has been defeated!" << endl;
    } else {
        UpdateTier();

        string tierAfter = m_tier;

        if (tierAfter != tierBefore) {
            cout << "The " << tierBefore << " is stripped down to a " 
                 << tierAfter << "!" << endl;
        } else {
            cout << "The " << tierBefore 
                 << " staggers but fights on. (HP: " << newHP << ")" << endl;
        }
    }

    return effectiveHits;
}