
#include <iostream>
#include <string>
#include <cctype>
#include <limits>
#include "IDS.hpp"


using namespace std;


int main() {

    bool access = false;
    int maxAttempts = 3;
    string inputUsername, inputPassword;
    string username = "George";
    string password = "Ochibo";

    int attempts = 0;

    while (attempts < maxAttempts) {

        cout << "\nEnter username: ";
        cin >> inputUsername;
        cout << "Enter password: ";
        cin >> inputPassword;


        if (username == inputUsername && password == inputPassword) {
            access = true;
            break;
        }
        else {
            attempts++;
            if (maxAttempts - attempts != 0) { //preventing instance of "Attempts remaining : 0"
                cout << "Invalid Credentials. Attempts remaining : " << maxAttempts - attempts << "\n";
            }

        }
    }
    if (!access) {
        cout << "Account Locked! Contact your Admin for Assistance.\n"; //clean one if access is denied
    }
    else {
        startSession(username);

    }

    return 0;
}

