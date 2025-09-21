/**********|**********|**********|
Program: Ramship.h.
Course: OOPDS
Trimester: 2410
Name: Amirah Shahul, Tharani a/p Thevantaran, Siti Sarah binti Zuki, Nadrah binti Mohd Razali
ID: 1221307550, 241UC2407Q, 241UC2409L, 1211108818
Lecture Section: TC1L
Tutorial Section: TT3L
Email: 1221307550@student.mmu.edu.my, 241UC2407Q@student.mmu.edu.my, 241UC2409L@student.mmu.edu.my, 1211108818@student.mmu.edu.my
Phone: 018-3585050, 017-8304919, 017-2795640, 017-297 6691
**********|**********|**********/
#ifndef RAM_SHIP_H
#define RAM_SHIP_H

#include <cstdlib> 
#include <iostream>
#include "Ship.h"
#include "Battlefield.h"

using namespace std;

class RamShip : virtual public Ship {
protected:
    Battlefield* battlefield;
public:
    RamShip(string n, int x, int y,char s, Battlefield* bf) 
        : Ship(n, x, y, s), battlefield(bf) {}

    void ram()  {
        int direction = rand() % 4;
        int newX = posX;
        int newY = posY;

        switch (direction) {
            case 0: newX--; break; // Up
            case 1: newX++; break; // Down
            case 2: newY--; break; // Left
            case 3: newY++; break; // Right
        }

        if (newX >= 0 && newX < battlefield->getRows() && 
            newY >= 0 && newY < battlefield->getCols() && 
            battlefield->getShipAt(newX, newY) == nullptr) {
            posX = newX;
            posY = newY;
            cout << name << " rams to (" << posX << ", " << posY << ")\n";
        } else {
            cout << name << " tries to ram but is blocked.\n";
        }
    }
};

#endif // RAM_SHIP_H
