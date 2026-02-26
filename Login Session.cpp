
#include <iostream>
#include <string>
#include <cctype>
#include <limits>


using namespace std;

void startSession(const string& username);
bool checkCaps(const string& password);
bool checkSmalls(const string& password);
bool checkSpecials(const string& password);
bool checkDigit(const string& password);
bool checkLength(const string& password);
string checkNewPassword(const string& newPassword);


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


    void startSession(const string& username) {
    cout << "\n=====================\n"
              "    User: " << username <<
            "\n=====================\n";
        cout << "\nWelcome, " << username << "!\n";
        int choice = 0;
        cout << "Session Started.";
        cout << "\n\n1. View Profile.\n2. Logout.\n3. Check New Password Strength.\n";

        while (choice != 1 && choice != 2 && choice != 3) {
            cout << "\nEnter your choice: ";
            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. Enter a number.\n";
                continue;
            }
            if (choice != 1 && choice != 2 && choice != 3) {
                cout << "Invalid Choice. Please try again.(Select 1 or 2 based on your preference.)\n";
            }
        }
        switch (choice) {
            case 1: cout << "======================\n" <<
                            "   Profile: " << username << "\n"
                            "======================\n";
                break;
            case 2: cout << "Logged out successfully.\n";
                break;
            case 3: cout << "========================\n" <<
                            "    Password Checker \n"
                            "=========================\n";
                break;
        }

    if (choice == 3) {
        int passChoice;
        string newPassword;
        do {
            cout << "\n Select from the options below:\n" <<
                    "1. Check new password." << endl <<
                    "2. Log Out." << endl;
            //clearing input buffer
            if (!(cin >> passChoice)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. Enter a number.\n";
                continue;
            }
            if (passChoice == 1) {
            cout << "Enter the new Password:";
            cin >> newPassword;
            cout << "Your new password is " << checkNewPassword(newPassword) << ".\n";
        }
            else {
                cout << "Invalid Choice. Please try again." << endl;
            }
        } while (passChoice != 2);
        if (passChoice == 2) {
            cout << "Logged out successfully." << endl;
        }
    }

    }
bool checkCaps(const string& password) {
    bool found = false;
    for (int i = 0; i < password.length(); i++) {
        if (isupper(password.at(i))) {
            found = true;
            break;
        }
    }
    return found;
}

bool checkSmalls(const string& password) {
    bool found = false;
    for (int i = 0; i < password.length(); i++) {
        if (islower(password.at(i))) {
            found = true;
            break;
        }
    }
    return found;
}
bool checkSpecials(const string& password) {
    bool found = false;
    for (int i = 0; i < password.length(); i++) {
        if (ispunct(password.at(i))) {
            found = true;
            break;
        }
    }
    return found;
}

bool checkDigit(const string& password) {
    bool found = false;
    for (int i = 0; i < password.length(); i++) {

        // Checking if it falls in the range 48 (0) to 57 (9)
        if (isdigit(password[i])) {
            found = true;
            break;
        }
    }
    return found;
}

bool checkLength(const string& password) {

    if (password.length() < 8) {
    return false;
    } else {
        return true;
    }
}

string checkNewPassword(const string& newPassword) {

    if (!checkLength(newPassword))
        return "Weak";

    if (checkCaps(newPassword) &&
        checkSmalls(newPassword) &&
        checkSpecials(newPassword) &&
        checkDigit(newPassword))
        return "Strong";

    return "Medium";
}

