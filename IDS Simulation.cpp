#include <iostream>
#include <vector>
#include <limits>

using namespace std;

struct Client {
    string ip;
    int totalFailures = 0;
    int consecutiveFailures = 0;
    int unacknowledgedFailures = 0;
    int attempts = 0;
    bool blocked;
    string status = "NORMAL";


    void updateStatus () {

        if (blocked) {
            status = "BLOCKED";
         }
         
          else if (attempts > 10 && ((double)consecutiveFailures / attempts) > 0.6) {
            status = "HIGH RISK";
         }
         else if (consecutiveFailures > 3) {
             status = "SUSPICIOUS";
         }
         else {
             status = "NORMAL";
         }
        }
    };

int main() {
    vector<Client> clients = {
        {"192.168.1.10", false},
        {"10.0.0.5", false},
        {"172.16.0.3", false}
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
                
                    client.consecutiveFailures++;
                    client.unacknowledgedFailures++;

                    cout << "Failed attempts: " << client.consecutiveFailures << endl;

                    if (client.consecutiveFailures > 5) {
                        client.blocked = true;
                        cout << "CRITICAL: IP BLOCKED due to excessive failures!\n";
                    }
                    else if (client.consecutiveFailures > 3) {
                        cout << "WARNING: Suspicious activity detected!\n";
                    }
                }
                else {
                    client.consecutiveFailures = 0;//I have modified here and I'll tell you why  
                    cout << "Login successful.\n";
                }
                loginSuccess = 3;
                if (client.attempts > 0) {
                    client.updateStatus();
                }
                break;

            }
         
        }

        if (!found) {
            cout << "Unknown IP address.\n";
        }
       
    }

 for (auto &client : clients) {
    cout << endl;
    cout << "Client IP: " << client.ip << endl;
    cout << "Login Attempts: " << client.attempts << endl;
    
    if (client.attempts > 0) {
    cout << "Failed Attempts: " << client.consecutiveFailures << endl;
    }
    cout << "Status: " << client.status << endl;
 }

    return 0;
}