/**********|**********|**********|
Program: Linkedlist.cpp.
Course: OOPDS
Trimester: 2410
Name: Amirah Shahul, Tharani a/p Thevantaran, Siti Sarah binti Zuki, Nadrah binti Mohd Razali
ID: 1221307550, 241UC2407Q, 241UC2409L, 1211108818
Lecture Section: TC1L
Tutorial Section: TT3L
Email: 1221307550@student.mmu.edu.my, 241UC2407Q@student.mmu.edu.my, 241UC2409L@student.mmu.edu.my, 1211108818@student.mmu.edu.my
Phone: 018-3585050, 017-8304919, 017-2795640, 017-297 6691
**********|**********|**********/
#include "LinkedList.h"

LinkedList::~LinkedList() {
    while (head) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

void LinkedList::addNode(string type, string id, int kills) {
    Node* newNode = new Node(type, id, kills);
    if (!head) {
        head = tail = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
    }
}

void LinkedList::removeFront() {
    if (isEmpty()) {
        cerr << "List is empty, cannot remove!" << endl;
        return;
    }
    Node* temp = head;
    head = head->next;
    delete temp;
    if (!head) {
        tail = nullptr; // If the list becomes empty, reset tail
    }
}

Node* LinkedList::getFront() const {
    return head;
}

bool LinkedList::isEmpty() const {
    return head == nullptr;
}

// Method to print all nodes in the list
void LinkedList::printList() const {
    Node* current = head;
    cout << "LinkedList:" << endl;
    while (current) {
        cout << "Ship " << current->shipType 
             << " (Kills: " << current->kills << ")" << endl;
        current = current->next;
    }
}

// Method to upgrade a ship based on its kills
void LinkedList::upgradeShip(Node* ship) {
    if (ship->shipType == "Robocop" && ship->kills >= 3) {
        ship->shipType = "TerminatorRobocop";
        cout << "Ship upgraded to TerminatorRobocop!" << endl;
    } else if (ship->shipType == "Battleship" && ship->kills >= 4) {
        ship->shipType = "Destroyer";
        cout << "Ship upgraded to Destroyer!" << endl;
    } else if (ship->shipType == "Terminator" && ship->kills >= 3) {
        ship->shipType = "TerminatorRobocop";
        cout << "Ship upgraded to TerminatorRobocop!" << endl;
    } else if (ship->shipType == "Cruiser" && ship->kills >= 3) {
        ship->shipType = "Destroyer";
        cout << "Ship upgraded to Destroyer!" << endl;
    } else if (ship->shipType == "TerminatorRobocop" && ship->kills >= 3) {
        ship->shipType = "UltimateRobot";
        cout << "Ship upgraded to UltimateRobot!" << endl;
    } else if (ship->shipType == "Destroyer" && ship->kills >= 3) {
        ship->shipType = "Supership";
        cout << "Ship upgraded to Supership!" << endl;
    } else if (ship->shipType == "BlueThunder" && ship->kills >= 3) {
        ship->shipType = "Madbot";
        cout << "Ship upgraded to Madbot!" << endl;   
    } else if (ship->shipType == "Frigate" && ship->kills >= 3) {
        ship->shipType = "Corvette";
        cout << "Ship upgraded to Corvette!" << endl;
    } else if (ship->shipType == "Madbot" && ship->kills >= 3) {
        ship->shipType = "RoboTank";
        cout << "Ship upgraded to RoboTank!" << endl;
    } else if (ship->shipType == "RoboTank" && ship->kills >= 3) {
        ship->shipType = "UltimateRobot";
        cout << "Ship upgraded to UltimateRobot!" << endl;
    } else if (ship->shipType == "Amphibious" && ship->kills >= 4) {
        ship->shipType = "Supership";
        cout << "Ship upgraded to Supership!" << endl;
    }
}

void LinkedList::removeNode(Node* target) {
    if (!head) return; // Empty list

    // If target is at the head
    if (head == target) {
        head = head->next;
        if (!head) tail = nullptr; // Update tail if list becomes empty
        delete target;
        return;
    }

    // Search for the node to remove
    Node* prev = head;
    Node* current = head->next;
    while (current) {
        if (current == target) {
            prev->next = current->next;
            if (current == tail) tail = prev; // Update tail if last node is removed
            delete current;
            return;
        }
        prev = current;
        current = current->next;
    }
}



void LinkedList::display() const {
    Node* current = head;
    cout << "Ships in LinkedList:\n";
    while (current) {
        cout << "Ship: " << current->shipType << " | ID: " << current->shipID 
             << " | Health: " << current->health << " | Kills: " << current->kills << endl;
        current = current->next;
    }
    cout << "----------------------\n";
}
