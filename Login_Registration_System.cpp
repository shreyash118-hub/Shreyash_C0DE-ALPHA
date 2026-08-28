/*
 * CodeAlpha_LoginRegistrationSystem
 * Task 2: Login and Registration System
 *
 * - Registers new users (validates input, blocks duplicate usernames).
 * - Stores credentials in a single file "users.txt" as:  username|hashedPassword
 * - Passwords are never stored in plain text — a simple salted hash is used.
 * - Login function verifies username + password against the stored hash.
 *
 * Note: The hash used here (a salted FNV-1a style hash) is for educational
 * purposes and is NOT a substitute for a real cryptographic hash (bcrypt,
 * Argon2, etc.) in a production system.
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <limits>
#include <cctype>

using namespace std;

const string USER_FILE = "users.txt";
const string SALT = "CodeAlpha_Salt_2025"; // fixed salt for demo purposes

// Simple, fast, non-cryptographic hash (FNV-1a) applied to salt+password.
// Good enough to avoid storing plain-text passwords in this demo project.
unsigned long long hashPassword(const string &password) {
    string salted = SALT + password;
    unsigned long long hash = 14695981039346656037ULL; // FNV offset basis
    const unsigned long long prime = 1099511628211ULL;
    for (unsigned char c : salted) {
        hash ^= c;
        hash *= prime;
    }
    return hash;
}

// Load all users from file into memory: username -> hashed password
unordered_map<string, unsigned long long> loadUsers() {
    unordered_map<string, unsigned long long> users;
    ifstream file(USER_FILE);
    if (!file.is_open()) return users; // file may not exist yet

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        size_t sep = line.find('|');
        if (sep == string::npos) continue;
        string username = line.substr(0, sep);
        unsigned long long hashed = stoull(line.substr(sep + 1));
        users[username] = hashed;
    }
    file.close();
    return users;
}

// Append a single new user record to the file
bool saveUser(const string &username, unsigned long long hashedPassword) {
    ofstream file(USER_FILE, ios::app);
    if (!file.is_open()) return false;
    file << username << "|" << hashedPassword << "\n";
    file.close();
    return true;
}

// Basic username validation: 3-20 chars, letters/digits/underscore only
bool isValidUsername(const string &username) {
    if (username.size() < 3 || username.size() > 20) return false;
    for (char c : username) {
        if (!isalnum(static_cast<unsigned char>(c)) && c != '_') return false;
    }
    return true;
}

// Basic password validation: at least 6 characters
bool isValidPassword(const string &password) {
    return password.size() >= 6;
}

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// ---------------- Registration ----------------
void registerUser() {
    cout << "\n----- User Registration -----\n";

    string username, password, confirmPassword;

    cout << "Choose a username (3-20 chars, letters/digits/underscore): ";
    cin >> username;

    if (!isValidUsername(username)) {
        cout << "Registration failed: invalid username format.\n";
        return;
    }

    auto users = loadUsers();
    if (users.find(username) != users.end()) {
        cout << "Registration failed: username '" << username << "' already exists.\n";
        return;
    }

    cout << "Choose a password (min 6 characters): ";
    cin >> password;

    if (!isValidPassword(password)) {
        cout << "Registration failed: password must be at least 6 characters.\n";
        return;
    }

    cout << "Confirm password: ";
    cin >> confirmPassword;

    if (password != confirmPassword) {
        cout << "Registration failed: passwords do not match.\n";
        return;
    }

    unsigned long long hashed = hashPassword(password);
    if (saveUser(username, hashed)) {
        cout << "Registration successful! You can now log in as '" << username << "'.\n";
    } else {
        cout << "Registration failed: could not write to user database.\n";
    }
}

// ---------------- Login ----------------
void loginUser() {
    cout << "\n----- User Login -----\n";

    string username, password;
    cout << "Username: ";
    cin >> username;
    cout << "Password: ";
    cin >> password;

    auto users = loadUsers();
    auto it = users.find(username);

    if (it == users.end()) {
        cout << "Login failed: username not found.\n";
        return;
    }

    unsigned long long hashed = hashPassword(password);
    if (it->second == hashed) {
        cout << "Login successful! Welcome back, " << username << ".\n";
    } else {
        cout << "Login failed: incorrect password.\n";
    }
}

// ---------------- Main Menu ----------------
int main() {
    int choice;

    cout << "========================================\n";
    cout << "     LOGIN & REGISTRATION SYSTEM\n";
    cout << "========================================\n";

    do {
        cout << "\nMenu:\n";
        cout << "  1. Register\n";
        cout << "  2. Login\n";
        cout << "  3. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            clearInputBuffer();
            continue;
        }

        switch (choice) {
            case 1: registerUser(); break;
            case 2: loginUser(); break;
            case 3: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice. Please select 1, 2, or 3.\n";
        }

    } while (choice != 3);

    return 0;
}
