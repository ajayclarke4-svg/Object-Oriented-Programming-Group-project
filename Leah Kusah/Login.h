#ifndef LOGIN_H
#define LOGIN_H

#include <iostream>
#include <string>
#include <conio.h>  // For _getch() to mask password with '*' on Windows
using namespace std;

class Login {
private:
    string validUser;
    string validPass;

    // Reads password while showing '*' instead of actual characters
    string readMaskedPassword() {
        string pass = "";
        char ch;
        while ((ch = _getch()) != '\r') { // '\r' is Enter on Windows
            if (ch == '\b') {              // Handle Backspace
                if (!pass.empty()) {
                    pass.pop_back();
                    cout << "\b \b";
                }
            } else {
                pass.push_back(ch);
                cout << '*';
            }
        }
        cout << endl;
        return pass;
    }

public:
    Login() {
        this->validUser = "admin";
        this->validPass = "add123";
    }

    Login(string user, string pass) {
        this->validUser = user;
        this->validPass = pass;
    }

    bool authenticate(int maxAttempts = 3) {
        cout << "========= KPFL LOGIN =========" << endl;
        for (int attempt = 1; attempt <= maxAttempts; attempt++) {
            string username;
            cout << "Username: ";
            getline(cin, username);

            cout << "Password: ";
            string password = readMaskedPassword();

            if (username == validUser && password == validPass) {
                cout << "Login successful! Welcome, " << username << ".\n" << endl;
                return true;
            }
            cout << "Invalid credentials. Attempts left: "
                 << (maxAttempts - attempt) << "\n" << endl;
        }
        cout << "Too many failed attempts. Exiting." << endl;
        return false;
    }
};

#endif