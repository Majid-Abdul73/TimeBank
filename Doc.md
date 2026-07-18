# Departmental Peer-Tutoring Time Bank

---

### 1. Introduction and Problem Statement
University students frequently encounter subjects where they excel, alongside subjects where they struggle. While traditional tutoring is an effective solution, it is often prohibitively expensive or difficult to schedule. 

To address this real-world campus problem, we have developed the **Departmental Peer-Tutoring Time Bank**. This system introduces a "Time Bank" exchange economy. Instead of paying with money, students trade their time. A student who tutors someone in a subject they are proficient in earns "hours," which they can then spend to request help in a subject they find difficult.

### 2. Project Objectives
- **Facilitate Peer Learning**: Create a platform where students can seamlessly exchange academic assistance.
- **Implement Core Computer Science Concepts**: Develop the system using C++ while applying fundamental Object-Oriented Programming (OOP) principles, clean coding practices, and efficient Data Structures and Algorithms (DSA).
- **Ensure Usability**: Provide a clean, beginner-friendly Command Line Interface (CLI) that is intuitive to use.


---

### 3. System Architecture and File Structure
The project is modularized into three main files to enforce a clean separation of concerns:

- **`Models.h` (Data Models)**
  - Encapsulates the state and behavior of the core entities in our domain.
  - Contains the `User` class (representing a student) and the `TutoringRequest` class (representing a request for help).
- **`System.h` (The Controller)**
  - Contains the `TimeBankSystem` class.
  - Acts as the central brain of the application. It stores the collections of users and requests in memory and houses the business logic (e.g., matching a request to a tutor, transferring hours).
- **`main.cpp` (The User Interface)**
  - Contains the application's entry point (`main()` function).
  - Handles the console-based menu, captures user input, and triggers the appropriate methods in the `TimeBankSystem`.

---

### 4. Object-Oriented Programming (OOP) Concepts Applied

#### A. Encapsulation
Encapsulation is the practice of bundling data and the methods that operate on that data into a single unit (a class), while restricting direct access to some of the object's components.
- **Implementation**: In the `User` class, sensitive attributes like `timeBalance` and `skills` are marked as `private`. They cannot be modified directly from outside the class.
- **Example**: To deduct hours from a user, the system must call the public method `debitHours(int hours)`. This method includes a built-in safety check to ensure a student cannot spend more hours than they possess, maintaining the integrity of the Time Bank.

#### B. Abstraction
Abstraction involves hiding complex implementation details and showing only the essential features of an object.
- **Implementation**: The `main.cpp` file does not need to know *how* a tutor is found. It simply calls `tbs.processPendingRequests()`. The complex logic of iterating through maps and comparing skills is abstracted away inside the `TimeBankSystem` class.

#### C. Classes and Objects
- **Implementation**: The system serves as a practical demonstration of mapping real-world entities to code. When "Alice" registers, the system instantiates a `User` object to represent her identity, skill set, and time currency.

---

### 5. Data Structures Used

Choosing the right data structure is critical for performance and maintainability.

#### A. `std::unordered_map` (Hash Map)
- **Where it is used**: In `TimeBankSystem`, users are stored in an `unordered_map` where the key is the User ID (e.g., "U001") and the value is the `User` object.
- **Why it was chosen**: Hash maps provide **$O(1)$ constant time complexity** for lookups. When a user logs in to create a request, the system can instantly locate their profile without having to scan through every registered user.

#### B. `std::vector` (Dynamic Array)
- **Where it is used**: 
  1. Inside the `User` class to store a list of subjects the student can teach (`skills`).
  2. Inside the `TimeBankSystem` to store the list of all `TutoringRequest` objects.
- **Why it was chosen**: Vectors dynamically resize themselves as elements are added, making them perfect for lists whose size is unknown at compile time. They also provide excellent iteration speed due to contiguous memory allocation.

---

### 6. Algorithms and Logic

#### The Matchmaking Algorithm
When the `processPendingRequests()` function is invoked, the system executes a specialized matching algorithm:
1. It iterates through all requests stored in the vector.
2. If it finds a request marked as `PENDING`, it extracts the `Subject` needed and the `RequesterId`.
3. It then performs a **Linear Search** across the hash map of registered users.
4. For each user, it checks two conditions:
   - *Condition 1*: Is this user someone other than the requester? (A student cannot tutor themselves).
   - *Condition 2*: Does this user have the required subject listed in their `skills` vector?
5. If both conditions are met, the algorithm links the Tutor's ID to the Request, changes the Request status to `MATCHED`, and moves on to the next request.

---

### 7. Step-by-Step System Flow
1. **Registration**: Students are added to the system via the `registerUser` function, initializing them with a default balance of 5 hours.
2. **Skill Addition**: Students add subjects they are strong in using `addSkillToUser`.
3. **Request Creation**: A student submits a `TutoringRequest`. The system verifies their balance before accepting it.
4. **Processing Matches**: The system algorithm pairs pending requests with capable, available tutors.
5. **Session Completion**: Once the tutoring session concludes in real life, the system administrator triggers `completeSession`. The system seamlessly deducts hours from the requester and credits them to the tutor.

---

### 8. How to Build and Run
This project uses a standard, beginner-friendly build process via the G++ compiler.

1. **Navigate to the Directory**:
   Open PowerShell or Command Prompt and change the directory to the project folder:
   ```bash
   cd c:\Users\HP\Desktop\cpp\TimeBank
   ```
2. **Compile the Code**:
   Execute the provided batch script. This script tells the compiler to use the C++14 standard and compile `main.cpp` into an executable named `TimeBank.exe`.
   ```bash
   .\build.bat
   ```
3. **Run the Application**:
   Once compilation is successful, start the system by typing:
   ```bash
   .\TimeBank.exe
   ```
