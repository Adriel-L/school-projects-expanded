/*****************************************
** File:    Game.cpp
** Project: CMSC 202 Project 4
** Author:  Adriel Lowe Nono
** Date:    4/16/26
** Section: 35
** E-mail:  aloweno1@umbc.edu
**
** This file contains the implementation of the Game class.
** It manages the overall gameplay including the main menu,
** tower placement, enemy spawning, combat resolution,
** and game progression.
*****************************************/
#include "Game.h"

// ===================== Constructor / Destructor =====================

Game::Game() : m_curRound(START_ROUND), m_curGold(START_GOLD), m_curLife(START_LIFE) {}

Game::~Game() {
    // Deallocate all enemies
    for (int i = 0; i < (int)m_enemies.size(); i++) {
        delete m_enemies[i];
    }
    m_enemies.clear();

    // Deallocate all towers
    for (int i = 0; i < (int)m_towers.size(); i++) {
        delete m_towers[i];
    }
    m_towers.clear();
}

// ===================== StartGame =====================

void Game::StartGame() {
    cout << "Welcome to UMBC Kingdom Rush!" << endl;
    cout << "Defend the realm against the Orc horde!" << endl;
    cout << endl;

    int choice = 0;
    do {
        choice = MainMenu();
    } while (choice != 6);
}

// ===================== MainMenu =====================

int Game::MainMenu() {
    int choice = 0;

    cout << "What would you like to do?" << endl;
    cout << "1. View Map" << endl;
    cout << "2. Build New Tower" << endl;
    cout << "3. Upgrade Existing Tower" << endl;
    cout << "4. Progress Round" << endl;
    cout << "5. Check Kingdom Status" << endl;
    cout << "6. Quit" << endl;

    cin >> choice;

    // Validate input
    while (choice < 1 || choice > 6) {
        cout << "What would you like to do?" << endl;
        cout << "1. View Map" << endl;
        cout << "2. Build New Tower" << endl;
        cout << "3. Upgrade Existing Tower" << endl;
        cout << "4. Progress Round" << endl;
        cout << "5. Check Kingdom Status" << endl;
        cout << "6. Quit" << endl;
        cin >> choice;
    }

    if (choice == 1) PrintMap();
    else if (choice == 2) BuyTower();
    else if (choice == 3) UpgradeTower();
    else if (choice == 4) PlayRound();
    else if (choice == 5) Stats();
    // choice == 6: quit — handled by StartGame loop

    return choice;
}

// ===================== PrintMap =====================

void Game::PrintMap() {
    for (int loc = 1; loc <= PATH_LENGTH; loc++) {
        cout << endl;
        cout << "** Location " << loc << " **" << endl;

        // --- Towers ---
        cout << "-- Towers --" << endl;
        bool foundTower = false;
        int towerNum = 1;
        for (int i = 0; i < (int)m_towers.size(); i++) {
            if (m_towers[i]->GetLocation() == loc) {
                cout << towerNum << ". " << *m_towers[i] << endl;
                towerNum++;
                foundTower = true;
            }
        }
        if (!foundTower) cout << "None" << endl;

        // --- Enemies ---
        cout << "<< Enemies >>" << endl;
        bool foundEnemy = false;
        for (int i = 0; i < (int)m_enemies.size(); i++) {
            if (m_enemies[i]->GetLocation() == loc) {
                cout << *m_enemies[i] << endl;
                foundEnemy = true;
            }
        }
        if (!foundEnemy) cout << "None" << endl;
    }
    cout << endl;
}

// ===================== Stats =====================

void Game::Stats() {
    cout << endl;
    cout << "** KINGDOM STATUS **" << endl;
    cout << left << setw(20) << "Current Round:" << m_curRound << endl;
    cout << left << setw(20) << "Towers Deployed:" << m_towers.size() << endl;
    cout << left << setw(20) << "Current Gold:" << m_curGold << endl;
    cout << left << setw(20) << "Kingdom Health:" << m_curLife << endl;
    cout << endl;
}

// ===================== BuyTower =====================

void Game::BuyTower() {
    int choice = 0;

    cout << endl;
    cout << "Which tower would you like to build?" << endl;
    cout << "1. Archer Tower  (Cost: " << COST_ARCHER << " gold)" << endl;
    cout << "2. Mage Tower    (Cost: " << COST_MAGE << " gold)" << endl;
    cout << "3. Artillery     (Cost: " << COST_ARTILLERY << " gold)" << endl;
    cout << "4. Cancel" << endl;

    cin >> choice;

    // Validate input
    while (choice < 1 || choice > 4) {
        cout << "Which tower would you like to build?" << endl;
        cout << "1. Archer Tower  (Cost: " << COST_ARCHER << " gold)" << endl;
        cout << "2. Mage Tower    (Cost: " << COST_MAGE << " gold)" << endl;
        cout << "3. Artillery     (Cost: " << COST_ARTILLERY << " gold)" << endl;
        cout << "4. Cancel" << endl;
        cin >> choice;
    }

    if (choice == 4) return; // Cancel

    // Check gold
    int cost = 0;
    if      (choice == 1) cost = COST_ARCHER;
    else if (choice == 2) cost = COST_MAGE;
    else if (choice == 3) cost = COST_ARTILLERY;

    if (m_curGold < cost) {
        cout << "Not enough gold!" << endl;
        return;
    }

    // Deduct gold and place tower
    m_curGold -= cost;
    PlaceTower(choice);
}

// ===================== PlaceTower =====================

void Game::PlaceTower(int choice) {
    int location = 0;

    cout << "Where would you like to place the tower? (1-" << PATH_LENGTH << ")" << endl;
    cin >> location;

    // Validate
    while (location < 1 || location > PATH_LENGTH) {
        cout << "Where would you like to place the tower? (1-" << PATH_LENGTH << ")" << endl;
        cin >> location;
    }

    Tower* newTower = nullptr;

    if (choice == 1) {
        newTower = new ArcherTower("archer", DAMAGE_ARCHER, location);
        cout << "Archer Tower built at location " << location << "!" << endl;
    } else if (choice == 2) {
        newTower = new MageTower("mage", DAMAGE_MAGE, location);
        cout << "Mage Tower built at location " << location << "!" << endl;
    } else if (choice == 3) {
        newTower = new Artillery("artillery", DAMAGE_ARTILLERY, location);
        cout << "Artillery Tower built at location " << location << "!" << endl;
    }

    if (newTower != nullptr) {
        m_towers.push_back(newTower);
    }
}

// ===================== UpgradeTower =====================

void Game::UpgradeTower() {
    if (m_towers.empty()) {
        cout << "No towers to upgrade!" << endl;
        return;
    }

    if (m_curGold < COST_UPGRADE) {
        cout << "Not enough gold to upgrade!" << endl;
        return;
    }

    cout << endl;
    cout << "Which tower would you like to upgrade? (1-" << m_towers.size() << ")" << endl;

    for (int i = 0; i < (int)m_towers.size(); i++) {
        cout << i + 1 << ". " << *m_towers[i] << endl;
    }

    int choice = 0;
    cin >> choice;

    // Validate
    while (choice < 1 || choice > (int)m_towers.size()) {
        cout << "Which tower would you like to upgrade? (1-" << m_towers.size() << ")" << endl;
        for (int i = 0; i < (int)m_towers.size(); i++) {
            cout << i + 1 << ". " << *m_towers[i] << endl;
        }
        cin >> choice;
    }

    // Apply upgrade
    Tower* t = m_towers[choice - 1];
    t->SetDamage(t->GetDamage() + UPGRADE_VALUE);
    m_curGold -= COST_UPGRADE;

    // Build display name
    string displayType = t->GetType();
    if (!displayType.empty()) displayType[0] = toupper(displayType[0]);
    cout << displayType << " Tower at location " << t->GetLocation() << " upgraded!" << endl;
}

// ===================== PlayRound =====================

void Game::PlayRound() {
    cout << endl;
    cout << "=== Wave " << m_curRound << " begins! ===" << endl;

    SpawnEnemies();
    ResolveCombat();
    RemoveDefeated();
    MoveEnemies();
    CheckPath();

    cout << "=== Wave " << m_curRound << " complete! ===" << endl;
    m_curRound++;
}

// ===================== SpawnEnemies =====================

void Game::SpawnEnemies() {
    // Spawn m_curRound enemies; enemy i has health i (1-indexed)
    for (int i = 1; i <= m_curRound; i++) {
        Orc* orc = new Orc(i, START_ENEMY);
        cout << "A " << orc->GetTier() << " marches toward the kingdom!" << endl;
        m_enemies.push_back(orc);
    }
}

// ===================== ResolveCombat =====================

void Game::ResolveCombat() {
    for (int i = 0; i < (int)m_towers.size(); i++) {
        int goldEarned = m_towers[i]->Attack(m_enemies);
        m_curGold += goldEarned;
    }
}

// ===================== RemoveDefeated =====================

void Game::RemoveDefeated() {
    // Run up to 5 passes to clear all defeated enemies
    for (int pass = 0; pass < 5; pass++) {
        for (int i = 0; i < (int)m_enemies.size(); i++) {
            if (m_enemies[i]->GetHealth() <= 0) {
                delete m_enemies[i];
                m_enemies.erase(m_enemies.begin() + i);
                i--; // adjust index after erase
            }
        }
    }
}

// ===================== MoveEnemies =====================

void Game::MoveEnemies() {
    cout << "The enemy horde advances!" << endl;
    for (int i = 0; i < (int)m_enemies.size(); i++) {
        m_enemies[i]->SetLocation(m_enemies[i]->GetLocation() + 1);
    }
}

// ===================== CheckPath =====================

void Game::CheckPath() {
    // Run up to 5 passes to remove all escaped enemies
    for (int pass = 0; pass < 5; pass++) {
        for (int i = 0; i < (int)m_enemies.size(); i++) {
            if (m_enemies[i]->GetLocation() >= PATH_LENGTH) {
                int damage = m_enemies[i]->GetHealth();
                m_curLife -= damage;

                cout << "A " << m_enemies[i]->GetTier()
                     << " breached the gates! Kingdom takes "
                     << damage << " damage!" << endl;

                delete m_enemies[i];
                m_enemies.erase(m_enemies.begin() + i);
                i--; // adjust index after erase

                // Check for game over
                if (m_curLife <= 0) {
                    cout << "The kingdom has fallen. Game over." << endl;
                    cout << "The kingdom thanks you for your service!" << endl;
                    exit(0);
                }
            }
        }
    }
}