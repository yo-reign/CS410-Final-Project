#include <iostream>
#include <limits>
#include <string>
#include <thread>
#include <chrono>

using namespace std;

// ===========================
// Global variables
// ===========================
// SECURITY VULNERABILITY:
// WARNING: Global mutable state (no encapsulation / no access control / no audit trail).
// Any function can modify these values, which is risky in larger programs.
int client1_choice = 1;
int client2_choice = 2;
int client3_choice = 1;
int client4_choice = 1;
int client5_choice = 2;

// Function declarations
int CheckUserPermissionAccess();
void DisplayInfo();
void ChangeCustomerChoice();

// Helper to safely read an int from stdin (prevents cin fail-state bugs).
static bool ReadInt(const string& prompt, int& out) {
    cout << prompt;
    if (!(cin >> out)) {
        // FIX: Clear bad input to prevent infinite loops / stale values.
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return false;
    }
    return true;
}

int main() {
    cout << "Created by Daniel Aguiar" << endl;

    int loginResult = 0;
    int menuChoice = 0;

    // ===========================
    // Login loop
    // ===========================
    // SECURITY VULNERABILITY (original):
    // Unlimited login attempts allow brute force and can cause DoS (infinite loop).
    //
    // FIX: (Project Two requirement: fix some vulnerabilities in main):
    // Add attempt limit + small delay (rate limiting) after failures.
    constexpr int kMaxLoginAttempts = 3;

    for (int attempts = 1; attempts <= kMaxLoginAttempts; attempts++) {
        loginResult = CheckUserPermissionAccess();

        if (loginResult == 1) {
            break; // Access granted
        }

        cout << "Invalid credentials. Please try again." << endl;

        // FIX: basic rate limiting slows brute-force attempts.
        this_thread::sleep_for(chrono::milliseconds(750));
    }

    if (loginResult != 1) {
        // FIX: stop after too many failures (prevents brute force).
        cout << "Too many failed login attempts. Exiting." << endl;
        return 1;
    }

    // ===========================
    // Main Menu Loop
    // ===========================
    while (true) {
        cout << "Hello! Welcome to our Investment Company" << endl;
        cout << "What would you like to do?" << endl;
        cout << "DISPLAY the client list (enter 1)" << endl;
        cout << "CHANGE a client's choice (enter 2)" << endl;
        cout << "Exit the program.. (enter 3)" << endl;

        // SECURITY VULNERABILITY (original):
        // cin >> menuChoice with no validation allows cin fail-state issues and
        // unexpected control flow.
        //
        // FIX: validate numeric input and range.
        if (!ReadInt("Enter choice: ", menuChoice)) {
            cout << "Invalid input (must be a number). Try again." << endl;
            continue;
        }

        if (menuChoice == 1) {
            DisplayInfo();
        } else if (menuChoice == 2) {
            ChangeCustomerChoice();
        } else if (menuChoice == 3) {
            cout << "You chose 3" << endl;
            break;
        } else {
            // FIX: handle out-of-range menu choices.
            cout << "Invalid menu choice. Please enter 1, 2, or 3." << endl;
        }
    }

    return 0;
}

// ===========================
// CheckUserPermissionAccess
// ===========================
int CheckUserPermissionAccess() {
    string username;
    string password;

    cout << "Enter your username:" << endl;
    cin >> username;

    cout << "Enter your password:" << endl;
    cin >> password;

    // SECURITY VULNERABILITY:
    // FIXME:Hardcoded password ("123") is recoverable via reverse engineering.
    // Password also handled as plaintext in memory.
    //
    // NOTE: In real systems, use salted password hashes + secure storage.
    // For course functionality, we keep simple behavior but strengthen logic slightly.

    const bool allowed =
        (username == "admin") && (password == "123"); // still hardcoded -> vulnerability

    // Best-effort cleanup (not perfect due to possible copies/SSO).
    for (char& c : password) {
        c = '\0';
    }

    return allowed ? 1 : 2;
}

// ===========================
// DisplayInfo
// ===========================
void DisplayInfo() {
    // SECURITY VULNERABILITY:
    // Potential information disclosure (prints client names + selections).
    cout << "  Client's Name    Service Selected (1 = Brokerage, 2 = Retirement)"
         << endl;

    cout << "1. Bob Jones selected option " << client1_choice << endl;
    cout << "2. Sarah Davis selected option " << client2_choice << endl;
    cout << "3. Amy Friendly selected option " << client3_choice << endl;
    cout << "4. Johnny Smith selected option " << client4_choice << endl;
    cout << "5. Carol Spears selected option " << client5_choice << endl;
}

// ===========================
// ChangeCustomerChoice
// ===========================
void ChangeCustomerChoice() {
    int clientNum = 0;
    int newService = 0;

    cout << "Enter the number of the client that you wish to change" << endl;

    // SECURITY VULNERABILITY (original):
    // No validation of numeric input; cin fail-state could break program logic.
    //
    // FIX: validate input.
    if (!ReadInt("Client number (1-5): ", clientNum)) {
        cout << "Invalid input (must be a number)." << endl;
        return;
    }

    cout << "Please enter the client's new service choice "
            "(1 = Brokerage, 2 = Retirement)"
         << endl;

    // FIX: validate input.
    if (!ReadInt("New service (1-2): ", newService)) {
        cout << "Invalid input (must be a number)." << endl;
        return;
    }

    // SECURITY VULNERABILITY (original):
    // No range checks allow invalid state (e.g., 999).
    //
    // FIX: enforce allowed ranges.
    if (clientNum < 1 || clientNum > 5) {
        cout << "Invalid client number. Must be 1 through 5." << endl;
        return;
    }
    if (newService != 1 && newService != 2) {
        cout << "Invalid service. Must be 1 or 2." << endl;
        return;
    }

    if (clientNum == 1) {
        client1_choice = newService;
    } else if (clientNum == 2) {
        client2_choice = newService;
    } else if (clientNum == 3) {
        client3_choice = newService;
    } else if (clientNum == 4) {
        client4_choice = newService;
    } else if (clientNum == 5) {
        client5_choice = newService;
    }
}
