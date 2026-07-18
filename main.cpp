/*
 * =========================================================================
 * Project: Departmental Peer-Tutoring Time Bank
 * Name: [Your Name Here]
 * Index Number: [Your Index Number Here]
 * Course: BSc Computer Science
 * Institution: Ghana Communication Technology University (GCTU)
 * Class/Level: [Your Class/Level Here]
 * =========================================================================
 */

#include "System.h"
#include <limits>
#include <iostream>

// ---------------------------------------------------------
// Main Function: Terminal user interface
// ---------------------------------------------------------
void printMenu() {
    std::cout << "\n=== Departmental Time Bank ===\n";
    std::cout << "1. Register User\n2. Add Skill\n3. Show Users\n";
    std::cout << "4. Request Help\n5. Process Matches\n6. Complete Session\n";
    std::cout << "7. Show Requests\n8. Exit\nChoice: ";
}

int main() {
    TimeBankSystem tbs;

    // Load initial sample data
    tbs.registerUser("U001", "Alice");
    tbs.addSkillToUser("U001", "C++");
    tbs.registerUser("U002", "Bob");
    tbs.addSkillToUser("U002", "Calculus");
    std::cout << "System initialized with sample data (Alice and Bob).\n";

    bool running = true;
    while (running) {
        printMenu();
        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue; // Handle invalid inputs seamlessly
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 1) {
            std::string id, name;
            std::cout << "User ID: "; std::getline(std::cin, id);
            std::cout << "Name: "; std::getline(std::cin, name);
            if (tbs.registerUser(id, name)) std::cout << "Registered!\n";
        } else if (choice == 2) {
            std::string id, skill;
            std::cout << "User ID: "; std::getline(std::cin, id);
            std::cout << "Skill: "; std::getline(std::cin, skill);
            if (tbs.addSkillToUser(id, skill)) std::cout << "Skill added!\n";
            else std::cout << "User not found.\n";
        } else if (choice == 3) {
            tbs.displayAllUsers();
        } else if (choice == 4) {
            std::string id, subject; int hours;
            std::cout << "Your User ID: "; std::getline(std::cin, id);
            std::cout << "Subject needed: "; std::getline(std::cin, subject);
            std::cout << "Hours: "; std::cin >> hours;
            tbs.createRequest(id, subject, hours);
        } else if (choice == 5) {
            tbs.processPendingRequests();
        } else if (choice == 6) {
            std::string reqId;
            std::cout << "Request ID (e.g. REQ1): "; std::getline(std::cin, reqId);
            tbs.completeSession(reqId);
        } else if (choice == 7) {
            tbs.displayAllRequests();
        } else if (choice == 8) {
            running = false;
        }
    }
    return 0;
}
