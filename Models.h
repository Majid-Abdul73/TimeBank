#ifndef MODELS_H
#define MODELS_H

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

// ---------------------------------------------------------
// User Class: Represents a student in the system
// ---------------------------------------------------------
class User {
private:
    std::string id;
    std::string name;
    int timeBalance; // Hours the user has available to spend
    std::vector<std::string> skills; // Subjects the user can teach

public:
    // Default and Parameterized Constructors
    User() : id(""), name(""), timeBalance(0) {}
    User(std::string id, std::string name, int initialBalance = 5) 
        : id(id), name(name), timeBalance(initialBalance) {}

    // Getters for accessing private data
    std::string getId() const { return id; }
    std::string getName() const { return name; }
    int getTimeBalance() const { return timeBalance; }
    
    // Check if the user has a specific skill
    bool hasSkill(const std::string& skill) const {
        return std::find(skills.begin(), skills.end(), skill) != skills.end();
    }

    // Add a new skill if not already present
    void addSkill(const std::string& skill) {
        if (!hasSkill(skill)) skills.push_back(skill);
    }

    // Deduct hours when requesting help
    bool debitHours(int hours) {
        if (timeBalance >= hours) {
            timeBalance -= hours;
            return true;
        }
        return false;
    }

    // Add hours when providing help
    void creditHours(int hours) { timeBalance += hours; }

    // Print user profile to the terminal
    void displayProfile() const {
        std::cout << "User ID: " << id << " | Name: " << name 
                  << " | Balance: " << timeBalance << " hours | Skills: ";
        if (skills.empty()) std::cout << "None";
        else for (const auto& s : skills) std::cout << s << " ";
        std::cout << "\n";
    }
};

// ---------------------------------------------------------
// TutoringRequest Class: Represents a request for help
// ---------------------------------------------------------
enum class RequestStatus { PENDING, MATCHED, COMPLETED };

class TutoringRequest {
private:
    std::string requestId;
    std::string requesterId;
    std::string subject;
    int hoursRequested;
    RequestStatus status;
    std::string matchedTutorId;

public:
    // Initialize a new pending request
    TutoringRequest(std::string id, std::string requester, std::string subject, int hours)
        : requestId(id), requesterId(requester), subject(subject), hoursRequested(hours), 
          status(RequestStatus::PENDING), matchedTutorId("") {}

    // Getters
    std::string getRequestId() const { return requestId; }
    std::string getRequesterId() const { return requesterId; }
    std::string getSubject() const { return subject; }
    int getHoursRequested() const { return hoursRequested; }
    RequestStatus getStatus() const { return status; }
    std::string getMatchedTutorId() const { return matchedTutorId; }

    // Update status when a tutor is found
    void setMatched(const std::string& tutorId) {
        status = RequestStatus::MATCHED;
        matchedTutorId = tutorId;
    }

    // Update status when the session is done
    void setCompleted() { status = RequestStatus::COMPLETED; }

    // Print request details to the terminal
    void displayRequest() const {
        std::cout << "Request ID: " << requestId << " | Subject: " << subject 
                  << " | Hours: " << hoursRequested << " | Status: ";
        if (status == RequestStatus::PENDING) std::cout << "PENDING";
        else if (status == RequestStatus::MATCHED) std::cout << "MATCHED (Tutor: " << matchedTutorId << ")";
        else std::cout << "COMPLETED";
        std::cout << "\n";
    }
};

#endif // MODELS_H
