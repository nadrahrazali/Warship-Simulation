/**********|**********|**********|
Program: Queue.h.
Course: OOPDS
Trimester: 2410
Name: Amirah Shahul, Tharani a/p Thevantaran, Siti Sarah binti Zuki, Nadrah binti Mohd Razali
ID: 1221307550, 241UC2407Q, 241UC2409L, 1211108818
Lecture Section: TC1L
Tutorial Section: TT3L
Email: 1221307550@student.mmu.edu.my, 241UC2407Q@student.mmu.edu.my, 241UC2409L@student.mmu.edu.my, 1211108818@student.mmu.edu.my
Phone: 018-3585050, 017-8304919, 017-2795640, 017-297 6691
**********|**********|**********/
#ifndef QUEUE_H
#define QUEUE_H

#include "LinkedList.h"
#include <iostream>

using namespace std;

// Queue class to manage ships using a linked list
class Queue {
private:
    LinkedList list; // Underlying linked list for the queue

public:
    // Constructor
    Queue() {}

    // Destructor to clean up memory
    ~Queue();

    // Method to add a ship to the end of the queue
    void enqueue(string type, string id, int kills = 0);

    // Method to remove a ship from the front of the queue
    void dequeue();

    // Method to get the front ship's data
    Node* front() const;

    // Method to check if the queue is empty
    bool isEmpty() const;

    // Method to print all ships in the queue
    void printQueue() const;

    // Method to upgrade the front ship
    void upgradeFront();
};

#endif // QUEUE_H