#include <iostream>
#include <string>

using namespace std;

// Global variables
int client1_choice = 1;
int client2_choice = 2;
int client3_choice = 1;
int client4_choice = 1;
int client5_choice = 2;

// Function declarations
int CheckUserPermissionAccess();
void DisplayInfo();
void ChangeCustomerChoice();

int main() {
    // 1. ADDED OUTPUT STATEMENT (Required by Rubric)
    cout << "Created by Daniel Aguiar" << endl;

    int loginResult = 0;
    int menuChoice = 0;

    // Login loop
    // Matches assembly block 0-2b
    while (true) {
        loginResult = CheckUserPermissionAccess();
        if (loginResult == 1) {
            break; // Access granted
        }
        cout << "Invalid Password. Please try again." << endl;
    }

    // Main Menu Loop
    // Matches assembly block 4d-114
    while (true) {
        cout << "Hello! Welcome to our Investment Company" << endl;
        cout << "What would you like to do?" << endl;
        cout << "DISPLAY the client list (enter 1)" << endl;
        cout << "CHANGE a client's choice (enter 2)" << endl;
        cout << "Exit the program.. (enter 3)" << endl;

        cin >> menuChoice;

        if (menuChoice == 1) {
            DisplayInfo();
        } else if (menuChoice == 2) {
            ChangeCustomerChoice();
        } else if (menuChoice == 3) {
            cout << "You chose 3" << endl;
            break; 
        }
    }

    return 0;
}

// Matches assembly block 120-240
int CheckUserPermissionAccess() {
    string username;
    string password;

    cout << "Enter your username:" << endl;
    cin >> username;

    cout << "Enter your password:" << endl;
    cin >> password;

    if (password == "123") {
        return 1;
    } else {
        return 2;
    }
}

// Matches assembly block 241-42c
void DisplayInfo() {
    cout << "  Client's Name    Service Selected (1 = Brokerage, 2 = Retirement)" << endl;
    
    // Printing hardcoded names found in hex dump
    cout << "1. Bob Jones selected option " << client1_choice << endl;
    cout << "2. Sarah Davis selected option " << client2_choice << endl;
    cout << "3. Amy Friendly selected option " << client3_choice << endl;
    cout << "4. Johnny Smith selected option " << client4_choice << endl;
    cout << "5. Carol Spears selected option " << client5_choice << endl;
}

// Matches assembly block 42d-4fa
void ChangeCustomerChoice() {
    int clientNum = 0;
    int newService = 0;

    cout << "Enter the number of the client that you wish to change" << endl;
    cin >> clientNum;

    cout << "Please enter the client's new service choice (1 = Brokerage, 2 = Retirement)" << endl;
    cin >> newService;

    // Logic to update the specific global variable based on selection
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
