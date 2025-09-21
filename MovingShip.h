/**********|**********|**********|
Program: MovingShip.h.
Course: OOPDS
Trimester: 2410
Name: Amirah Shahul, Tharani a/p Thevantaran, Siti Sarah binti Zuki, Nadrah binti Mohd Razali
ID: 1221307550, 241UC2407Q, 241UC2409L, 1211108818
Lecture Section: TC1L
Tutorial Section: TT3L
Email: 1221307550@student.mmu.edu.my, 241UC2407Q@student.mmu.edu.my, 241UC2409L@student.mmu.edu.my, 1211108818@student.mmu.edu.my
Phone: 018-3585050, 017-8304919, 017-2795640, 017-297 6691
**********|**********|**********/
#ifndef MOVING_SHIP_H
#define MOVING_SHIP_H

#include "Ship.h"
#include "Battlefield.h"
#include <cstdlib> // For rand()
#include <iostream> // For cout
using namespace std;

class MovingShip : virtual public Ship {
protected:
    Battlefield* battlefield;
public:
    MovingShip(string n, int x, int y,char s, Battlefield* bf) : Ship (n, x, y, s), battlefield(bf) {}

    void move()  {
        int direction = rand() % 4;
        int newX = posX;
        int newY = posY;

        switch (direction) {
            case 0: newX--; break; // Up
            case 1: newX++; break; // Down
            case 2: newY--; break; // Left
            case 3: newY++; break; // Right
        }

        // Ensure the new position is within the battlefield boundaries and not occupied
        if (newX >= 0 && newX < battlefield->getRows() && newY >= 0 && newY < battlefield->getCols() && battlefield->getShipAt(newX, newY) == nullptr) {
            posX = newX;
            posY = newY;
            std::cout << name << " moves to (" << posX << ", " << posY << ")\n";
        } else {
            std::cout << name << " tries to move to an occupied or out of bounds position and stays at (" << posX << ", " << posY << ")\n";
        }
    }
};

#endif // MOVING_SHIP_H
