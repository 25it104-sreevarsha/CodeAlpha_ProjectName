#include <iostream>
#include <fstream>
#include <string>
using namespace std;

void registerUser() {
    string username, password, existingUser, existingPass;
    cout << "\n=== User Registration ===\n";
    cout << "Enter new username: ";
    cin >> username;
    cout << "Enter new password: ";
    cin >> password;

    ifstream checkFile("users.txt");
    while (checkFile >> existingUser >> existingPass) {
        if (existingUser == username) {
            cout << "Username already exists! Try another.\n";
            checkFile.close();
            return;
        }
    }
    checkFile.close();

    ofstream file("users.txt", ios::app);
    file << username << " " << password << endl;
    file.close();

    cout << "Registration successful! You can now log in.\n";
}

void loginUser() {
    string username, password, u, p;
    bool found = false;

    cout << "\n=== User Login ===\n";
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;

    ifstream file("users.txt");
    while (file >> u >> p) {
        if (u == username && p == password) {
            found = true;
            break;
        }
    }
    file.close();

    if (found)
        cout << "Login successful! Welcome, " << username << "!\n";
    else
        cout << "Login failed! Invalid credentials.\n";
}

int main() {
    int choice;

    do {
        cout << "\n===== LOGIN & REGISTRATION SYSTEM =====\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: registerUser(); break;
            case 2: loginUser(); break;
            case 3: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 3);

    return 0;
}

