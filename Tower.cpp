/*****************************************
** File:    Tower.cpp
** Project: CMSC 202 Project 4
** Author:  Adriel Lowe Nono
** Date:    4/16/26
** Section: 35
** E-mail:  aloweno1@umbc.edu
**
** This file contains the implementation of the Tower class.
** It defines the base attributes and behaviors shared by all
** tower types, including damage, type, and location.
*****************************************/

#include "Tower.h"

// Default constructor
Tower::Tower() : m_damage(0), m_type(""), m_location(0) {}

// Parameterized constructor
Tower::Tower(string type, int damage, int location)
    : m_damage(damage), m_type(type), m_location(location) {}

// Virtual destructor
Tower::~Tower() {}

// Getters
int    Tower::GetDamage()   { return m_damage;   }
string Tower::GetType()     { return m_type;     }
int    Tower::GetLocation() { return m_location; }

// Setters
void Tower::SetDamage(int damage)      { m_damage = damage;     }
void Tower::SetType(string type)       { m_type = type;         }
void Tower::SetLocation(int location)  { m_location = location; }

// Overloaded output operator
// Format: "<Type> Tower: Location <loc>  Damage: <dmg>"
ostream& operator<<(ostream& os, Tower& t) {
    // Capitalize first letter of type for display
    string displayType = t.m_type;
    if (!displayType.empty()) {
        displayType[0] = toupper(displayType[0]);
    }
    os << displayType << " Tower: Location " << t.m_location
       << "  Damage: " << t.m_damage;
    return os;
}