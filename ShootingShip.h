/**********|**********|**********|
Program: Shootingship.h.
Course: OOPDS
Trimester: 2410
Name: Amirah Shahul, Tharani a/p Thevantaran, Siti Sarah binti Zuki, Nadrah binti Mohd Razali
ID: 1221307550, 241UC2407Q, 241UC2409L, 1211108818
Lecture Section: TC1L
Tutorial Section: TT3L
Email: 1221307550@student.mmu.edu.my, 241UC2407Q@student.mmu.edu.my, 241UC2409L@student.mmu.edu.my, 1211108818@student.mmu.edu.my
Phone: 018-3585050, 017-8304919, 017-2795640, 017-297 6691
**********|**********|**********/
#ifndef SHOOTING_SHIP_H
#define SHOOTING_SHIP_H

#include "Ship.h"
#include "Battlefield.h"
#include <cstdlib>
#include <iostream>

class ShootingShip : virtual public Ship {
protected:
    Battlefield* battlefield;
public:
    ShootingShip(string n, int x, int y, char s, Battlefield* bf) 
        : Ship(n, x, y, s), battlefield(bf) {}

    void shoot()  {
        int direction = rand() % 8;
        int targetX = posX;
        int targetY = posY;

        switch (direction) {
            case 0: targetY -= 1; break; // Up
            case 1: targetY += 1; break; // Down
            case 2: targetX -= 1; break; // Left
            case 3: targetX += 1; break; // Right
            case 4: targetX -= 1; targetY -= 1; break; // Up-Left
            case 5: targetX += 1; targetY -= 1; break; // Up-Right
            case 6: targetX -= 1; targetY += 1; break; // Down-Left
            case 7: targetX += 1; targetY += 1; break; // Down-Right
        }

        if (battlefield->isValidCoordinate(targetX, targetY)) {
            cout << name << " shoots at (" << targetX << ", " << targetY << ")\n";
        } else {
            cout << name << " tries to shoot out of bounds at (" << targetX << ", " << targetY << ")\n";
        }
    }
};

#endif // SHOOTING_SHIP_H
