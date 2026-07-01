/*****************************************
** File:    Enemy.cpp
** Project: CMSC 202 Project 4
** Author:  Adriel Lowe Nono
** Date:    4/16/26
** Section: 35
** E-mail:  aloweno1@umbc.edu
**
** This file contains the implementation of the Enemy class.
** It provides base functionality for all enemy types,
** including managing health and location on the path.
*****************************************/

#include "Enemy.h"

// Default constructor
Enemy::Enemy() : m_health(0), m_location(0) {}

// Parameterized constructor
Enemy::Enemy(int health, int location) : m_health(health), m_location(location) {}

// Virtual destructor
Enemy::~Enemy() {}

// Getters
int Enemy::GetHealth() { return m_health; }
int Enemy::GetLocation() { return m_location; }

// Setters
void Enemy::SetHealth(int health) { m_health = health; }
void Enemy::SetLocation(int location) { m_location = location; }

// Overloaded output operator
// Format: "Enemy: <tier>  HP: <health>"
ostream& operator<<(ostream& os, Enemy& e) {
    os << "Enemy: " << e.GetTier() << "  HP: " << e.GetHealth();
    return os;
}