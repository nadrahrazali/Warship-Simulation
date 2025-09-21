/**********|**********|**********|
Program: ship.h.
Course: OOPDS
Trimester: 2410
Name: Amirah Shahul, Tharani a/p Thevantaran, Siti Sarah binti Zuki, Nadrah binti Mohd Razali
ID: 1221307550, 241UC2407Q, 241UC2409L, 1211108818
Lecture Section: TC1L
Tutorial Section: TT3L
Email: 1221307550@student.mmu.edu.my, 241UC2407Q@student.mmu.edu.my, 241UC2409L@student.mmu.edu.my, 1211108818@student.mmu.edu.my
Phone: 018-3585050, 017-8304919, 017-2795640, 017-297 6691
**********|**********|**********/
#ifndef SHIP_H
#define SHIP_H

#include <string>
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

class Ship {
protected:
    string name;
    int posX, posY;
    int lives;
    int shoots;
    int deathCount;
    bool active; // To track if the ship is active or waiting to respawn
    char symbol; // Symbol representing the ship

public:
    // Updated constructor to take symbol as a parameter
    Ship(string n, int x, int y, char s) 
        : name(n), posX(x), posY(y), lives(3), shoots(0), deathCount(0), active(true), symbol(s) {}

    virtual ~Ship() {}

    string getName() const { return name; }
    int getX() const { return posX; }
    int getY() const { return posY; }
    int getLives() const { return lives; }

    void loseLife() { 
        if (lives > 0) {
            lives--;
            deactivate();
        } 
    }

    bool isAlive() { return lives > 0; }
    bool isDead() { return lives <= 0; }

    void incrementShoots() { shoots++; }
    int getShoots() const { return shoots; }
    void incrementDeaths() { deathCount++; }
    int getDeaths() const { return deathCount; }

    void setPosition(int x, int y) { posX = x; posY = y; }
    bool isActive() const { return active; }
    void deactivate() { active = false; }
    void activate() { active = true; }
    void setShoots(int k) { shoots = k; }

    // New function to return the ship's symbol
    char getSymbol() const { return symbol; }

    // Modify `getDisplayChar()` to return `symbol`
    virtual char getDisplayChar() const  { return symbol; }


    virtual void stepping() = 0;
    virtual void move() = 0;
    virtual void ram() = 0;
    virtual void seeing() = 0;
    virtual void shoot() = 0;
    virtual void action() = 0;
};

#endif // SHIP_H