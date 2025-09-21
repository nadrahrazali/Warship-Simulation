/**********|**********|**********|
Program: Frigate.h.
Course: OOPDS
Trimester: 2410
Name: Amirah Shahul, Tharani a/p Thevantaran, Siti Sarah binti Zuki, Nadrah binti Mohd Razali
ID: 1221307550, 241UC2407Q, 241UC2409L, 1211108818
Lecture Section: TC1L
Tutorial Section: TT3L
Email: 1221307550@student.mmu.edu.my, 241UC2407Q@student.mmu.edu.my, 241UC2409L@student.mmu.edu.my, 1211108818@student.mmu.edu.my
Phone: 018-3585050, 017-8304919, 017-2795640, 017-297 6691
**********|**********|**********/
#ifndef FRIGATE_H
#define FRIGATE_H

#include "ShootingShip.h"
#include "Battlefield.h"

class Frigate : public ShootingShip {
    Battlefield* battlefield;
    int firingDirection;

public:
    Frigate(string n, int x, int y, char s, Battlefield* bf) 
        : Ship (n, x, y, '@'), ShootingShip(n, x, y, '@', bf), battlefield(bf), firingDirection(0) {
            bf->addShip(this);
        }

    void shoot() {
        int direction[4][2] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}}; // Up, Right, Down, Left
        int targetX = posX + direction[firingDirection][0];
        int targetY = posY + direction[firingDirection][1];

        firingDirection = (firingDirection + 1) % 4; // Rotate direction after shooting

        if (battlefield->isValidCoordinate(targetX, targetY)) {
            Ship* targetShip = battlefield->getShipAt(targetX, targetY);
            if (targetShip != nullptr && targetShip->getName() != name) {
                cout << name << " fires at (" << targetX << ", " << targetY << ") and hits " << targetShip->getName() << "!\n";
                battlefield->removeShip(targetShip);
                incrementShoots();
            } else {
                cout << name << " fires at (" << targetX << ", " << targetY << ") but misses.\n";
            }
        } else {
            cout << name << " tries to fire out of range.\n";
        }
    }

    void action() {
        shoot();
        cout << name << " is engaging in battle.\n";
    }

    char getDisplayChar() const{
        return '@';
    }
};

#endif
