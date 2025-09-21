/**********|**********|**********|
Program: Cruiser.h.
Course: OOPDS
Trimester: 2410
Name: Amirah Shahul, Tharani a/p Thevantaran, Siti Sarah binti Zuki, Nadrah binti Mohd Razali
ID: 1221307550, 241UC2407Q, 241UC2409L, 1211108818
Lecture Section: TC1L
Tutorial Section: TT3L
Email: 1221307550@student.mmu.edu.my, 241UC2407Q@student.mmu.edu.my, 241UC2409L@student.mmu.edu.my, 1211108818@student.mmu.edu.my
Phone: 018-3585050, 017-8304919, 017-2795640, 017-297 6691
**********|**********|**********/
#ifndef CRUISER_H
#define CRUISER_H

#include "MovingShip.h"
#include "RamShip.h"
#include "SeeingShip.h"
#include "Battlefield.h"

class Cruiser : public MovingShip, public RamShip, public SeeingShip {
    Battlefield* battlefield;
public:
    Cruiser(string n, int x, int y, char s, Battlefield* bf) 
        : Ship (n, x, y, '$'), MovingShip(n, x, y, '$', bf), RamShip(n, x, y, '$', bf), SeeingShip(n, x, y, '$'), battlefield(bf) {
            bf->addShip(this);
        }

    void move()  {
        cout << name << " moves forward aggressively.\n";
    }

    void ram() {
        cout << name << " rams into an enemy ship!\n";
    }

    void seeing()  {
        cout << name << " scans its surroundings.\n";
    }

    void action()  {
        seeing();
        move();
        ram();
        cout << name << " is engaging in combat.\n";
    }

    char getDisplayChar() const  {
        return '$';
    }
};

#endif
