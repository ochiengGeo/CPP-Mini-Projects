#include <iostream>
#include <vector>
#include <limits>

using namespace std;

struct Client {
    string ip;
    int failedAttempts;
    int attempts = 0;
    bool blocked;
    string status;
};

int main() {
    vector<Client> clients = {
        {"192.168.1.10", 0, false},
        {"10.0.0.5", 0, false},
        {"172.16.0.3", 0, false}
    };

    string inputIP;
   short int loginSuccess = 3; //Ensures the condition for the while loop is not met at the first iteration
//I have changed it from bool since there would be risk of getting into an infinite loop.
    while (true) {
        cout << "\nEnter IP address (or type exit): ";
        cin >> inputIP;

        if (inputIP == "exit")
            break;

        bool found = false;

        for (auto &client : clients) {

            if (client.ip == inputIP) {
                found = true;
                

                if (client.blocked) {
                    cout << "ALERT: Blocked IP attempted access!\n";
                    break;
                }

                client.attempts ++;

              while (loginSuccess != 1 && loginSuccess != 2  ) {
                cout << "Was login successful? (1 = yes, 2 = no): ";
                if (!(cin >> loginSuccess) /*For character(s)*/ || (loginSuccess != 1 && loginSuccess != 2) /*For number not 1 and 2*/  ) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid input! \n\n";
                    continue;
                    
                }
            }

                if (loginSuccess == 2) { 
                
                    client.failedAttempts++;

                    cout << "Failed attempts: " << client.failedAttempts << endl;

                    if (client.failedAttempts > 5) {
                        client.blocked = true;
                        cout << "CRITICAL: IP BLOCKED due to excessive failures!\n";
                    }
                    else if (client.failedAttempts > 3) {
                        cout << "WARNING: Suspicious activity detected!\n";
                    }
                }
                else {
                    client.failedAttempts = 0;
                    cout << "Login successful. Counter reset.\n";
                }
                loginSuccess = 3;

                if (client.failedAttempts > 5) {
                   client.status = "BLOCKED";
                }
                
                 else if (client.attempts > 10 && (client.failedAttempts / client.attempts) > 0.6) {
                   client.status = "HIGH RISK";
                }
                else if (client.failedAttempts > 3) {
                    client.status = "SUSPICIOUS";
                }
                else {
                    client.status = "NORMAL";
                }
                break;

            }
         
        }

        if (!found) {
            cout << "Unknown IP address.\n";
        }
       
    }
//IP
//Total attempts
//Failed attempts
//Status (Normal / Suspicious / Blocked / High Risk)
 for (auto &client : clients) {
    cout << endl;
    cout << "Client IP: " << client.ip << endl;
    cout << "Client Attempts: " << client.attempts << endl;
    cout << "Failed Attempts: " << client.failedAttempts << endl;
    cout << "Status: " << client.status << endl;
 }

    return 0;
}