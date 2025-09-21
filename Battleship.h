/**********|**********|**********|
Program: Battleship.h.
Course: OOPDS
Trimester: 2410
Name: Amirah Shahul, Tharani a/p Thevantaran, Siti Sarah binti Zuki, Nadrah binti Mohd Razali
ID: 1221307550, 241UC2407Q, 241UC2409L, 1211108818
Lecture Section: TC1L
Tutorial Section: TT3L
Email: 1221307550@student.mmu.edu.my, 241UC2407Q@student.mmu.edu.my, 241UC2409L@student.mmu.edu.my, 1211108818@student.mmu.edu.my
Phone: 018-3585050, 017-8304919, 017-2795640, 017-297 6691
**********|**********|**********/


#ifndef BATTLESHIP_H
#define BATTLESHIP_H

#include "MovingShip.h"
#include "ShootingShip.h"
#include "SeeingShip.h"
#include "Battlefield.h"

class Battleship : public MovingShip, public ShootingShip, public SeeingShip {
    Battlefield* battlefield;
public:
    Battleship(string n, int x, int y, char s, Battlefield* bf) 
        : Ship (n, x, y, '*'), MovingShip(n, x, y, '*', bf), ShootingShip(n, x, y, '*',bf), SeeingShip(n, x, y, '*'), battlefield(bf) {
            bf->addShip(this);
        }

    void shoot()  {
        int maxRange = 5;
        int targetX = posX + (rand() % (maxRange * 2 + 1)) - maxRange;
        int targetY = posY + (rand() % (maxRange * 2 + 1)) - maxRange;

        if (battlefield->isValidCoordinate(targetX, targetY)) {
            Ship* targetShip = battlefield->getShipAt(targetX, targetY);
            if (targetShip != nullptr && targetShip->getName() != name) {
                cout << name << " fires at (" << targetX << ", " << targetY << ") and hits " << targetShip->getName() << "!\n";
                battlefield->removeShip(targetShip);
                incrementShoots();
            } else {
                cout << name << " fires at (" << targetX << ", " << targetY << ") but misses!\n";
            }
        } else {
            cout << name << " tries to shoot out of range!\n";
        }
    }

    void action() {
        seeing();
        move();
        for (int i = 0; i < 4; ++i) ram();
        cout << name << " has " << getShoots() << " kills.\n";
    }

    char getDisplayChar() const  {
        return '*';
    }

    void ram()  {
        // No specific ram behavior for Battleship
    }

    void move()  {
        cout << name << " moves strategically.\n";
    }

    void seeing()  {
        cout << name << " scans the battlefield.\n";
    }

    void stepping()  {
        // Since Battleship does not use stepping, provide an empty override
    }
};

#endif
