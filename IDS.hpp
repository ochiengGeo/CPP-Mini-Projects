#include <iostream>

using namespace std;

void startSession(const string& username);
bool checkCaps(const string& password);
bool checkSmalls(const string& password);
bool checkSpecials(const string& password);
bool checkDigit(const string& password);
bool checkLength(const string& password);
string checkNewPassword(const string& newPassword);