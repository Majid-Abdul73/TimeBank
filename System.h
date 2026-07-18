#ifndef SYSTEM_H
#define SYSTEM_H

#include "Models.h"
#include <unordered_map>

// ---------------------------------------------------------
// TimeBankSystem Class: The main application controller
// ---------------------------------------------------------
class TimeBankSystem {
private:
    std::unordered_map<std::string, User> users; // Fast lookups by User ID
    std::vector<TutoringRequest> requests;       // Stores all requests
    int nextRequestId;                           // Auto-incrementing ID for requests

public:
    TimeBankSystem() : nextRequestId(1) {}

    // Add a new user to the system
    bool registerUser(const std::string& id, const std::string& name) {
        if (users.find(id) != users.end()) {
            std::cout << "User with ID " << id << " already exists!\n";
            return false;
        }
        users[id] = User(id, name);
        return true;
    }

    // Add a skill to an existing user
    bool addSkillToUser(const std::string& userId, const std::string& skill) {
        if (users.find(userId) != users.end()) {
            users[userId].addSkill(skill);
            return true;
        }
        return false;
    }

    // Create a new request for help
    void createRequest(const std::string& requesterId, const std::string& subject, int hours) {
        if (users.find(requesterId) == users.end()) {
            std::cout << "Requester not found.\n";
            return;
        }
        if (users[requesterId].getTimeBalance() < hours) {
            std::cout << "Insufficient time balance.\n";
            return;
        }
        std::string reqId = "REQ" + std::to_string(nextRequestId++);
        requests.push_back(TutoringRequest(reqId, requesterId, subject, hours));
        std::cout << "Request created: " << reqId << "\n";
    }

    // Find tutors for all pending requests
    void processPendingRequests() {
        int matchCount = 0;
        for (auto& req : requests) {
            if (req.getStatus() == RequestStatus::PENDING) {
                // Search for a user with the required skill who is not the requester
                for (auto& pair : users) {
                    User& potentialTutor = pair.second;
                    if (potentialTutor.getId() != req.getRequesterId() && potentialTutor.hasSkill(req.getSubject())) {
                        req.setMatched(potentialTutor.getId());
                        std::cout << "Matched Request " << req.getRequestId() << " with Tutor " << potentialTutor.getName() << "\n";
                        matchCount++;
                        break;
                    }
                }
            }
        }
        if (matchCount == 0) std::cout << "No new matches found.\n";
    }

    // Transfer hours and mark a matched session as completed
    void completeSession(const std::string& requestId) {
        for (auto& req : requests) {
            if (req.getRequestId() == requestId && req.getStatus() == RequestStatus::MATCHED) {
                User& requester = users[req.getRequesterId()];
                User& tutor = users[req.getMatchedTutorId()];
                
                if (requester.debitHours(req.getHoursRequested())) {
                    tutor.creditHours(req.getHoursRequested());
                    req.setCompleted();
                    std::cout << "Session completed! Hours transferred.\n";
                } else {
                    std::cout << "Requester doesn't have enough balance!\n";
                }
                return;
            }
        }
        std::cout << "Valid matched request ID not found.\n";
    }

    // Output all users to terminal
    void displayAllUsers() const {
        std::cout << "\n--- Users ---\n";
        for (const auto& pair : users) pair.second.displayProfile();
    }

    // Output all requests to terminal
    void displayAllRequests() const {
        std::cout << "\n--- Requests ---\n";
        for (const auto& req : requests) req.displayRequest();
    }
};

#endif // SYSTEM_H
