/**********|**********|**********|
Program: Queue.cpp.
Course: OOPDS
Trimester: 2410
Name: Amirah Shahul, Tharani a/p Thevantaran, Siti Sarah binti Zuki, Nadrah binti Mohd Razali
ID: 1221307550, 241UC2407Q, 241UC2409L, 1211108818
Lecture Section: TC1L
Tutorial Section: TT3L
Email: 1221307550@student.mmu.edu.my, 241UC2407Q@student.mmu.edu.my, 241UC2409L@student.mmu.edu.my, 1211108818@student.mmu.edu.my
Phone: 018-3585050, 017-8304919, 017-2795640, 017-297 6691
**********|**********|**********/
#include "queue.h"
#include <iostream>

using namespace std;

// Destructor to clean up memory
Queue::~Queue() {
    while (!isEmpty()) {
        dequeue();
    }
}

// Method to add a ship to the end of the queue
void Queue::enqueue(string type, string id, int kills) {
    list.addNode(type, id, kills);
}

// Method to remove a ship from the front of the queue
void Queue::dequeue() {
    if (!isEmpty()) {
        list.removeFront();
    } else {
        cout << "Queue is empty, cannot dequeue!" << endl;
    }
}

// Method to get the front ship's data
Node* Queue::front() const {
    return list.getFront();
}

// Method to check if the queue is empty
bool Queue::isEmpty() const {
    return list.isEmpty();
}

// Method to print all ships in the queue
void Queue::printQueue() const {
    list.printList();
}

// Method to upgrade the front ship
void Queue::upgradeFront() {
    Node* frontShip = front();
    if (frontShip) {
        list.upgradeShip(frontShip);
    } else {
        cout << "No ships in the queue to upgrade!" << endl;
    }
}