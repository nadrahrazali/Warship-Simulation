/**********|**********|**********|
Program: Supership.h.
Course: OOPDS
Trimester: 2410
Name: Amirah Shahul, Tharani a/p Thevantaran, Siti Sarah binti Zuki, Nadrah binti Mohd Razali
ID: 1221307550, 241UC2407Q, 241UC2409L, 1211108818
Lecture Section: TC1L
Tutorial Section: TT3L
Email: 1221307550@student.mmu.edu.my, 241UC2407Q@student.mmu.edu.my, 241UC2409L@student.mmu.edu.my, 1211108818@student.mmu.edu.my
Phone: 018-3585050, 017-8304919, 017-2795640, 017-297 6691
**********|**********|**********/
#ifndef SUPERSHIP_H
#define SUPERSHIP_H

#include "MovingShip.h"
#include "ShootingShip.h"
#include "Battlefield.h"

class SuperShip : public MovingShip, public ShootingShip {
    Battlefield* battlefield;
public:
    SuperShip(string n, int x, int y, char s, Battlefield* bf) 
        : Ship(n, x, y, 'S'), MovingShip(n, x, y, 'S', bf), ShootingShip(n, x, y, 'S', bf), battlefield(bf) {
        bf->addShip(this);
    }

    void shoot()  {
        for (int i = 0; i < 3; i++) {
            int targetX = rand() % battlefield->getRows();
            int targetY = rand() % battlefield->getCols();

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
    }

    void action()  {
        move();
        shoot();
        cout << name << " is dominating the battlefield.\n";
    }

    char getDisplayChar() const {
        return 'S';
    }
};

#endif
