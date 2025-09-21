/**********|**********|**********|
Program: LinkedList.h.
Course: OOPDS
Trimester: 2410
Name: Amirah Shahul, Tharani a/p Thevantaran, Siti Sarah binti Zuki, Nadrah binti Mohd Razali
ID: 1221307550, 241UC2407Q, 241UC2409L, 1211108818
Lecture Section: TC1L
Tutorial Section: TT3L
Email: 1221307550@student.mmu.edu.my, 241UC2407Q@student.mmu.edu.my, 241UC2409L@student.mmu.edu.my, 1211108818@student.mmu.edu.my
Phone: 018-3585050, 017-8304919, 017-2795640, 017-297 6691
**********|**********|**********/
#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <iostream>
#include "nodes.h"

using namespace std;

class LinkedList {
private:
    Node* head;
    Node* tail;

public:
    LinkedList() : head(nullptr), tail(nullptr) {}
    ~LinkedList();

    void addNode(string type, string id, int kills);
    void removeFront();
    Node* getFront() const;
    bool isEmpty() const;
    void printList() const;
    void upgradeShip(Node* ship);
    void removeNode(Node* target);
    void display() const;


};

#endif // LINKEDLIST_H