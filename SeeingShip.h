/**********|**********|**********|
Program: seeingship.h.
Course: OOPDS
Trimester: 2410
Name: Amirah Shahul, Tharani a/p Thevantaran, Siti Sarah binti Zuki, Nadrah binti Mohd Razali
ID: 1221307550, 241UC2407Q, 241UC2409L, 1211108818
Lecture Section: TC1L
Tutorial Section: TT3L
Email: 1221307550@student.mmu.edu.my, 241UC2407Q@student.mmu.edu.my, 241UC2409L@student.mmu.edu.my, 1211108818@student.mmu.edu.my
Phone: 018-3585050, 017-8304919, 017-2795640, 017-297 6691
**********|**********|**********/
#ifndef SEEING_SHIP_H
#define SEEING_SHIP_H

#include "Ship.h"

class SeeingShip : virtual public Ship {
public:
    SeeingShip(string n, int x, int y, char s) : Ship(n, x, y, s) {}
    void seeing()  {
        cout << name << " looks around at (" << posX << ", " << posY << ")\n";
    }
};

#endif // SEEING_SHIP_H
