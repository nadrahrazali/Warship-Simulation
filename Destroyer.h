/**********|**********|**********|
Program: Destroyer.h.
Course: OOPDS
Trimester: 2410
Name: Amirah Shahul, Tharani a/p Thevantaran, Siti Sarah binti Zuki, Nadrah binti Mohd Razali
ID: 1221307550, 241UC2407Q, 241UC2409L, 1211108818
Lecture Section: TC1L
Tutorial Section: TT3L
Email: 1221307550@student.mmu.edu.my, 241UC2407Q@student.mmu.edu.my, 241UC2409L@student.mmu.edu.my, 1211108818@student.mmu.edu.my
Phone: 018-3585050, 017-8304919, 017-2795640, 017-297 6691
**********|**********|**********/
#ifndef DESTROYER_H
#define DESTROYER_H

#include "MovingShip.h"
#include "ShootingShip.h"
#include "SeeingShip.h"
#include "RamShip.h"
#include "Battlefield.h"

class Destroyer : public MovingShip, public ShootingShip, public SeeingShip, public RamShip {
    Battlefield* battlefield;
public:
    // FIXED: Added 'bf' to ShootingShip and RamShip constructors
    Destroyer(string n, int x, int y, char s, Battlefield* bf) 
        : Ship (n, x, y, '#'), 
          MovingShip(n, x, y, '#', bf), 
          ShootingShip(n, x, y, '#', bf), 
          SeeingShip(n, x, y, '#'), 
          RamShip(n, x, y, '#', bf), 
          battlefield(bf) {
            bf->addShip(this);
        }

    void shoot() {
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
            cout << name << " tries to shoot at (" << targetX << ", " << targetY << ") but it's out of range!\n";
        }
    }

    void stepping() {
        Ship* targetShip = battlefield->getShipAt(posX, posY);
        if (targetShip != nullptr && targetShip->getName() != name) {
            cout << name << " steps on and hits " << targetShip->getName() << " at (" << posX << ", " << posY << ")!\n";
            battlefield->removeShip(targetShip);
            incrementShoots();
        } else {
            cout << name << " tries to step but finds no enemy at (" << posX << ", " << posY << ")!\n";
        }
    }

    void action() {
        seeing();
        move();
        for (int i = 0; i < 3; ++i) shoot();
        for (int i = 0; i < 1; ++i) stepping();
        cout << name << " has " << getShoots() << " kills.\n";
    }

    char getDisplayChar() const  {
        return '#'; // Display character for Destroyer
    }
};

#endif // DESTROYER_H