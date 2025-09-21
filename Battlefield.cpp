/**********|**********|**********|
Program: Battlefield.cpp.
Course: OOPDS
Trimester: 2410
Name: Amirah Shahul, Tharani a/p Thevantaran, Siti Sarah binti Zuki, Nadrah binti Mohd Razali
ID: 1221307550, 241UC2407Q, 241UC2409L, 1211108818
Lecture Section: TC1L
Tutorial Section: TT3L
Email: 1221307550@student.mmu.edu.my, 241UC2407Q@student.mmu.edu.my, 241UC2409L@student.mmu.edu.my, 1211108818@student.mmu.edu.my
Phone: 018-3585050, 017-8304919, 017-2795640, 017-297 6691
**********|**********|**********/

#include "Battlefield.h"
#include <iostream>

using namespace std;

// Constructor
Battlefield::Battlefield(int r, int c) : rows(r), cols(c), shipCount(0) {
    initializeBattlefield();
    clear();
}

// Check if coordinates are valid
bool Battlefield::isValidCoordinate(int x, int y) const {
    return (x >= 0 && x < rows && y >= 0 && y < cols);
}

// Get number of rows
int Battlefield::getRows() const {
    return rows;
}

// Get number of columns
int Battlefield::getCols() const {
    return cols;
}

// Add a ship to the battlefield
void Battlefield::addShip(Ship* ship) {
    if (shipCount < 3) {
        ships[shipCount++] = ship;
    }
}

// Remove a ship from the battlefield
void Battlefield::removeShip(Ship* ship) {
    for (int i = 0; i < shipCount; ++i) {
        if (ships[i] == ship) {
            ship->loseLife();
            cout << ship->getName() << " has " << ship->getLives() << " lives left!\n";
            if (!ship->isAlive()) {
                cout << ship->getName() << " is permanently destroyed.\n";
                delete ship;
            } else {
                respawnQueue.push(ship);
            }
            for (int j = i; j < shipCount - 1; ++j) {
                ships[j] = ships[j + 1];
            }
            shipCount--;
            field[ship->getX()][ship->getY()] = '0';
            break;
        }
    }
}

// Respawn ships
void Battlefield::respawnShips() {
    while (!respawnQueue.empty() && shipCount < 3) {
        Ship* ship = respawnQueue.front();
        respawnQueue.pop();
        if (ship->isAlive()) {
            ship->activate();
            cout << ship->getName() << " has been activated!\n";
            int x, y;
            do {
                x = rand() % rows;
                y = rand() % cols;
            } while (getShipAt(x, y) != nullptr || battlefield[x][y] != 0);
            ship->setPosition(x, y);
            addShip(ship);
            cout << ship->getName() << " has respawned at (" << x << "," << y << ") and is ready to move.\n";
        } else {
            ship->deactivate();
            cout << ship->getName() << " is not active and won't respawn.\n";
        }
    }
}

// Get ship at given coordinates
Ship* Battlefield::getShipAt(int x, int y) {
    for (int i = 0; i < shipCount; ++i) {
        if (ships[i]->getX() == x && ships[i]->getY() == y) {
            return ships[i];
        }
    }
    return nullptr;
}

// Place ships on the battlefield
void Battlefield::placeShips() {
    clear();
    for (int i = 0; i < shipCount; ++i) {
        Ship* ship = ships[i];
        if (ship->isActive()) {
            int x = ship->getX();
            int y = ship->getY();
            if (x >= 0 && x < rows && y >= 0 && y < cols && battlefield[x][y] == 0) {
                field[x][y] = ship->getDisplayChar();
            }
        }
    }
}
// Initialize the battlefield
void Battlefield::initializeBattlefield() {
    int fixedBattlefield[11][11] = {
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 1, 1, 1, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0}
    };

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            battlefield[i][j] = fixedBattlefield[i][j];
        }
    }
}

// Display the battlefield
void Battlefield::display() const {
    cout << "Displaying battlefield:\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << field[i][j] << " ";
        }
        cout << endl;
    }
}

// Move ships
void Battlefield::moveShips() {
    for (int i = 0; i < shipCount; ++i) {
        if (ships[i]->isActive()) {
            removeShip(ships[i]);
            ships[i]->move();
            addShip(ships[i]);
        }
    }
}
void Battlefield::clear() {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            field[i][j] = (battlefield[i][j] == 1) ? '1' : '0';
        }
    }
}

// Add pause after every 10 turns
void Battlefield::pauseAfterTurns(int turn) {
    if ((turn + 1) % 10 == 0) {
        cout << "\nPaused after 10 turns. Press Enter to continue...\n";
        cin.get(); // Waits for user input before proceeding
    }
}

