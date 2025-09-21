/**********|**********|**********|
Program: main.cpp.
Course: OOPDS
Trimester: 2410
Name: Amirah Shahul, Tharani a/p Thevantaran, Siti Sarah binti Zuki, Nadrah binti Mohd Razali
ID: 1221307550, 241UC2407Q, 241UC2409L, 1211108818
Lecture Section: TC1L
Tutorial Section: TT3L
Email: 1221307550@student.mmu.edu.my, 241UC2407Q@student.mmu.edu.my, 241UC2409L@student.mmu.edu.my, 1211108818@student.mmu.edu.my
Phone: 018-3585050, 017-8304919, 017-2795640, 017-297 6691
**********|**********|**********/


#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <thread>
#include <chrono>
#include <queue>
#include "Battlefield.h"
#include "LinkedList.h"
#include "queue.h"
#include "MovingShip.h"
#include "ShootingShip.h"
#include "SeeingShip.h"
#include "RamShip.h"
#include "Battleship.h"
#include "Cruiser.h"
#include "Destroyer.h"
#include "Frigate.h"
#include "Amphibious.h"
#include "Corvette.h"
#include "Supership.h"

using namespace std;
using namespace std::this_thread; // sleep_for, sleep_until
using namespace std::chrono; // nanoseconds, system_clock, seconds

queue<Node*> respawnQueue;
// Load game settings from file
void loadGameSettings(const string &filename, int &iterations, int &width, int &height) {
    ifstream file(filename);
    
    // Check if file opened correctly
    if (!file.is_open()) {
        cerr << "Error: Could not open " << filename << endl;
        exit(1);
    }

    // 🔹 DEBUG: Print the entire file before parsing
    cout << "Reading from file: " << filename << endl;
    string line;
    while (getline(file, line)) {
        cout << "DEBUG: " << line << endl;
    }

    // Reset file state and seek to the beginning before parsing
    file.clear();
    file.seekg(0);

    // 🔹 Try to read game settings
    if (!(file >> iterations >> width >> height)) {
        cerr << "Error: Invalid data in file! (Check first three numbers: iterations, width, height)" << endl;
        exit(1);
    }

    // 🔹 Debugging output after parsing
    cout << "Loaded settings: Iterations=" << iterations << ", Width=" << width << ", Height=" << height << endl;

    // Validate values
    if (iterations <= 0 || width <= 0 || height <= 0) {
        cerr << "Error: Invalid game settings! Iterations, width, and height must be positive numbers." << endl;
        exit(1);
    }
}


void processAttack(Node* attacker, Node* &defender, LinkedList &defenderList, vector<vector<string> > &battlefield, queue<Node*> respawnQueue){
        if (!defender) return;  
        int damage = rand() % 2 + 1;
        defender->health -= damage;

        cout << "[ATTACK] " << attacker->shipType << " (" << attacker->shipID << ") attacked " 
             << defender->shipType << " (" << defender->shipID << ") dealing " 
             << damage << " damage! Health left: " << defender->health << "\n";

        if (defender->health <= 0) {
            cout << "[DESTROYED] " << defender->shipType << " (" << defender->shipID << ") has been destroyed!\n";
            attacker->kills++;  //  tracks kills
        if (defender->lives > 1) {
                defender->lives--;  //  Reduce lives
                defender->health = 100;  //  Restore health
                respawnQueue.push(defender);  //  Send to queue for re-entry
                cout << "[RESPAWN] " << defender->shipType << " will re-enter. Lives left: " << defender->lives << "\n";
                // Move to next ship before deleting
            Node* toDelete = defender;
            defender = defender->next;  // Move before deleting
            defenderList.removeNode(toDelete);
            } else {
                cout << "[ELIMINATED] " << defender->shipType << " has no lives left!\n";
            Node* toDelete = defender;
            defender = defender->next;
            defenderList.removeNode(toDelete);
        }
    }
}


int main() {
    cout << "Starting game simulation...\n";
    srand(time(0));

    int iterations, width, height;
    loadGameSettings("game.txt", iterations, width, height);
    cout << "Loaded game settings: Iterations=" << iterations << ", Width=" << width << ", Height=" << height << endl;

     vector<vector<string> > battlefield(height, vector<string>(width, "."));

    // Define fixed islands based on the latest layout
    vector<pair<int, int> > islands;
islands.push_back(make_pair(7, 1));
islands.push_back(make_pair(8, 1));
islands.push_back(make_pair(7, 2));
islands.push_back(make_pair(8, 2));
islands.push_back(make_pair(4, 4));
islands.push_back(make_pair(4, 5));
islands.push_back(make_pair(4, 6));
islands.push_back(make_pair(5, 8));
islands.push_back(make_pair(6, 8));
islands.push_back(make_pair(7, 8));
islands.push_back(make_pair(7, 9));

    LinkedList teamA, teamB;
teamA.addNode("Battleship", "1*", 100);
teamA.addNode("Battleship", "2*", 100);
teamA.addNode("Battleship", "3*", 100);
teamA.addNode("Battleship", "4*", 100);
teamA.addNode("Battleship", "5*", 100);

teamA.addNode("Cruiser", "1$", 100);
teamA.addNode("Cruiser", "2$", 100);
teamA.addNode("Cruiser", "3$", 100);
teamA.addNode("Cruiser", "4$", 100);

teamA.addNode("Destroyer", "1#", 100);
teamA.addNode("Destroyer", "2#", 100);
teamA.addNode("Destroyer", "3#", 100);
teamA.addNode("Destroyer", "4#", 100);

teamA.addNode("Frigate", "1@", 100);
teamA.addNode("Frigate", "2@", 100);
teamA.addNode("Frigate", "3@", 100);

teamA.addNode("Amphibious", "A", 100);

// Team B Ships
teamB.addNode("Battleship", ">1", 100);
teamB.addNode("Battleship", ">2", 100);

teamB.addNode("Cruiser", "<1", 100);
teamB.addNode("Cruiser", "<2", 100);
teamB.addNode("Cruiser", "<3", 100);

    cout << "Teams initialized.\n";

    // Game loop
    for (int turn = 0; turn < iterations; turn++) {
        cout << "\n===============================";
        cout << "\n         Turn " << turn + 1;
        cout << "\n===============================\n";
        
        // Reset the battlefield each turn
        for (auto &row : battlefield) fill(row.begin(), row.end(), '.');
        for (const auto &island : islands) {
            battlefield[island.second][island.first] = 'I';
        }

        // Process team A ships
        Node* shipA = teamA.isEmpty() ? nullptr : teamA.getFront();
        Node* shipB = teamB.isEmpty() ? nullptr : teamB.getFront();


        while (shipA) {
            int newX = rand() % width;
            int newY = rand() % height;
            cout << "[TEAM A] " << shipA->shipType << " moves to (" << newX << ", " << newY << ").\n";
            processAttack(shipA, shipB, teamB, battlefield, respawnQueue);
            // Check if position is occupied by another ship
            if (battlefield[newY][newX] != ".") {
                cout << "[TEAM A] " << shipA->shipType << " couldn't move due to collision!\n";
                shipA = shipA->next;
                continue;
            }

            // Update battlefield and handle damage
            if (battlefield[newY][newX] == ".") 
    battlefield[newY][newX] = shipA->shipID;

            int damage = rand() % 2 + 1;
            shipA->health -= damage;
            if (damage > 0) {
                cout << "[TEAM A] " << shipA->shipType << " took " << damage << " damage! Health: " << shipA->health << "\n";
            }

            // Check if ship is destroyed
            if (shipA->health <= 0) {
                cout << "[TEAM A] " << shipA->shipType << " has been destroyed!\n";
                // Find the attacker and update its kills
                if (shipB) shipB->kills++;
                Node* toDelete = shipA;
                shipA = shipA->next;
                teamA.removeNode(toDelete);
                continue;
            }
            shipA = shipA->next;
        }

        // Process team B ships
        shipA = teamA.getFront();
        while (shipB) {
            int newX = rand() % width;
            int newY = rand() % height;
            cout << "[TEAM B] " << shipB->shipType << " moves to (" << newX << ", " << newY << ").\n";
            processAttack(shipB, shipA, teamA, battlefield, respawnQueue);
            // Check if position is occupied by another ship
            if (battlefield[newY][newX] != ".") {
                cout << "[TEAM B] " << shipB->shipType << " couldn't move due to collision!\n";
                shipB = shipB->next;
                continue;
            }

            // Update battlefield and handle damage
             if (battlefield[newY][newX] == ".") 
    battlefield[newY][newX] = shipB->shipID;

            int damage = rand() % 2 + 1;
            shipB->health -= damage;
            if (damage > 0) {
                cout << "[TEAM B] " << shipB->shipType << " took " << damage << " damage! Health: " << shipB->health << "\n";
            }

            // Check if ship is destroyed
            if (shipB->health <= 0) {
                cout << "[TEAM B] " << shipB->shipType << " has been destroyed!\n";
                // Find the attacker and update its kills
            if (shipA) shipA->kills++;
                Node* toDelete = shipB;
                shipB = shipB->next;
                teamB.removeNode(toDelete);
                continue;
            }
            shipB = shipB->next;
        }
        //  Respawn 2 ships per turn
        int shipsToRespawn = min(2, (int)respawnQueue.size());  // Limit to 2 ships
    for (int i = 0; i < shipsToRespawn; i++) {
        Node* ship = respawnQueue.front();
        respawnQueue.pop();
         if (!ship) continue;
        // Place ship at a random position
        int newX = rand() % width;
        int newY = rand() % height;
        cout << "[RESPAWNING] " << ship->shipType << " (" << ship->shipID << ") re-entering at (" << newX << ", " << newY << ")\n";

        // Add back to the correct team
        if (ship->shipID.find("1") != string::npos) {
            teamA.addNode(ship->shipType, ship->shipID, ship->health);
        } else {
            teamB.addNode(ship->shipType, ship->shipID, ship->health);
        }
    }

        // Display battlefield with correct formatting using setw to align columns
        cout << "\nCurrent Battlefield:\n";
        for (int j = 0; j < width; j++) {
            cout << setw(3) << j << " "; // Print column numbers with setw(2) to align
        }
        cout << endl;

        for (int i = 0; i < height; i++) {
            cout << setw(2) << i << " "; // Align row numbers using setw(2)
            for (int j = 0; j < width; j++) {
                cout << setw(3) << battlefield[i][j]; // Ensure each cell is 3 characters wide
            }
            cout << endl;
        }


        if ((turn + 1) % 10 == 0) {
            cout << "\nPaused after 10 turns. Press Enter to continue...\n";
            cin.ignore();
        }
    }
    cout << "Game simulation finished.\n";

     if (teamA.getFront()) {
        cout << "\nWinner: Team A! Remaining ships:\n";
        teamA.display();
    } else if (teamB.getFront()) {
        cout << "\nWinner: Team B! Remaining ships:\n";
        teamB.display();
    } else {
        cout << "\nIt's a draw! No ships remaining.\n";
    }
    return 0;
}
//g++ main.cpp queue.cpp LinkedList.cpp Battlefield.cpp -o main

