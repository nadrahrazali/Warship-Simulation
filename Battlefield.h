/**********|**********|**********|
Program: battlefield.h.
Course: OOPDS
Trimester: 2410
Name: Amirah Shahul, Tharani a/p Thevantaran, Siti Sarah binti Zuki, Nadrah binti Mohd Razali
ID: 1221307550, 241UC2407Q, 241UC2409L, 1211108818
Lecture Section: TC1L
Tutorial Section: TT3L
Email: 1221307550@student.mmu.edu.my, 241UC2407Q@student.mmu.edu.my, 241UC2409L@student.mmu.edu.my, 1211108818@student.mmu.edu.my
Phone: 018-3585050, 017-8304919, 017-2795640, 017-297 6691
**********|**********|**********/


#ifndef BATTLEFIELD_H
#define BATTLEFIELD_H

#include <queue>
#include <cstdlib>
#include <ctime>
#include "Ship.h"
#include "LinkedList.h"

using namespace std;

class Battlefield {
private:
    int rows, cols;
    char field[11][11];  // Battlefield display grid
    int battlefield[11][11];  // Fixed matrix with values 0 and 1
    LinkedList teamA, teamB;  // Store team ships
    queue<Ship*> respawnQueue;  // Queue for ships waiting to respawn
    int shipCount;
    Ship* ships[3]; // Array to store pointers to ships (max 3 ships)

public:
    Battlefield(int r, int c);

    // Battlefield functionalities
    bool isValidCoordinate(int x, int y) const;
    int getRows() const;
    int getCols() const;
    void display() const;

    // Ship functionalities
    void addShip(Ship* ship);
    void removeShip(Ship* ship);
    void respawnShips();
    Ship* getShipAt(int x, int y);

    // Placing & moving ships
    void placeShips();
    void moveShips();
    void pauseAfterTurns(int turn); 
    
private:
    void initializeBattlefield();
    void clear();
};

#endif // BATTLEFIELD_H