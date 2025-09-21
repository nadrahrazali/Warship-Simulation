/**********|**********|**********|
Program: Amphibious.h
Course: OOPDS
Trimester: 2410
Name: Amirah Shahul, Tharani a/p Thevantaran, Siti Sarah binti Zuki, Nadrah binti Mohd Razali
ID: 1221307550, 241UC2407Q, 241UC2409L, 1211108818
Lecture Section: TC1L
Tutorial Section: TT3L
Email: 1221307550@student.mmu.edu.my, 241UC2407Q@student.mmu.edu.my, 241UC2409L@student.mmu.edu.my, 1211108818@student.mmu.edu.my
Phone: 018-3585050, 017-8304919, 017-2795640, 017-297 6691
**********|**********|**********/

#ifndef AMPHIBIOUS_H
#define AMPHIBIOUS_H

#include "MovingShip.h"
#include "ShootingShip.h"
#include "Battlefield.h"

class Amphibious : public MovingShip, public ShootingShip {
    Battlefield* battlefield;
public:
    Amphibious(string n, int x, int y, char s, Battlefield* bf) 
        : Ship(n, x, y, 'A'), MovingShip(n, x, y,'A', bf), ShootingShip(n, x, y, 'A', bf), battlefield(bf) {
        bf->addShip(this);
    }

    void move()  {
        int direction = rand() % 4;
        int newX = posX, newY = posY;

        switch (direction) {
            case 0: newX--; break;
            case 1: newX++; break;
            case 2: newY--; break;
            case 3: newY++; break;
        }

        if (battlefield->isValidCoordinate(newX, newY)) {
            posX = newX;
            posY = newY;
            cout << name << " moves to (" << posX << ", " << posY << ").\n";
        } else {
            cout << name << " cannot move.\n";
        }
    }

    void action()  {
        move();
        shoot();
        cout << name << " is engaging.\n";
    }
    

    void ram() {
        cout << name << " rams into enemy!" << endl;
    }

    char getDisplayChar() const  {
        return 'A';
    }
};

#endif
