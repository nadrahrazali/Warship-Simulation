/**********|**********|**********|
Program: Corvette.h.
Course: OOPDS
Trimester: 2410
Name: Amirah Shahul, Tharani a/p Thevantaran, Siti Sarah binti Zuki, Nadrah binti Mohd Razali
ID: 1221307550, 241UC2407Q, 241UC2409L, 1211108818
Lecture Section: TC1L
Tutorial Section: TT3L
Email: 1221307550@student.mmu.edu.my, 241UC2407Q@student.mmu.edu.my, 241UC2409L@student.mmu.edu.my, 1211108818@student.mmu.edu.my
Phone: 018-3585050, 017-8304919, 017-2795640, 017-297 6691
**********|**********|**********/
#ifndef CORVETTE_H
#define CORVETTE_H

#include "ShootingShip.h"
#include "Battlefield.h"
#include <cstdlib>
#include <iostream>

class Corvette : public ShootingShip {
    Battlefield* battlefield;
public:
    Corvette(string n, int x, int y, char s,  Battlefield* bf) 
        : Ship(n, x, y,'C'), ShootingShip(n, x, y, 'C', bf), battlefield(bf) {
        bf->addShip(this);
    }

    void shoot() {
        int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}}; // Up, Down, Left, Right
        int dir = rand() % 4;
        int targetX = posX + directions[dir][0];
        int targetY = posY + directions[dir][1];

        if (battlefield->isValidCoordinate(targetX, targetY)) {
            Ship* targetShip = battlefield->getShipAt(targetX, targetY);
            if (targetShip != nullptr && targetShip->getName() != name) {
                cout << name << " fires at (" << targetX << ", " << targetY << ") and hits " << targetShip->getName() << "!\n";
                battlefield->removeShip(targetShip);
                incrementShoots();
            } else {
                cout << name << " fires but misses.\n";
            }
        }
    }

  

    void action()  {
        shoot();
        cout << name << " is engaging in battle.\n";
    }

    char getDisplayChar() const {
        return 'C';
    }
};

#endif
