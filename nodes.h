/**********|**********|**********|
Program: Nodes.h.
Course: OOPDS
Trimester: 2410
Name: Amirah Shahul, Tharani a/p Thevantaran, Siti Sarah binti Zuki, Nadrah binti Mohd Razali
ID: 1221307550, 241UC2407Q, 241UC2409L, 1211108818
Lecture Section: TC1L
Tutorial Section: TT3L
Email: 1221307550@student.mmu.edu.my, 241UC2407Q@student.mmu.edu.my, 241UC2409L@student.mmu.edu.my, 1211108818@student.mmu.edu.my
Phone: 018-3585050, 017-8304919, 017-2795640, 017-297 6691
**********|**********|**********/
#ifndef NODES_H
#define NODES_H

#include <iostream>
using namespace std;

struct Node {
    string shipType;
    string shipID;
    int kills;
    int health; 
    int lives;
    Node* next;

    Node(string type, string id, int h=3, int k = 0)
        : shipType(type), shipID(id), health(h), lives(3), kills(k), next(nullptr) {}

    // Operator Overloading (Equality Check)
    bool operator==(const Node& other) const {
        return (shipID == other.shipID);
    }
};

#endif