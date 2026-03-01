#include <iostream>
#include <limits>
#include <string>
#include <cctype>
using namespace std;

string opt (int choice);
int stdSV (int shiftVal); //ensures shift value is always a positive integer
string caesarCypher (string message, int ShiftVal);
void getShift(int &shiftVal);
void getChoice(int &choice);

int main () {
/* just confirming smth..    
int numl = -2345;
int nums = -2345;
cout << "\nThe std Shift for " << numl << " is ";
if (numl > 0) {
while (numl > 26) {
    numl -= 26;
} 
}
else {
    while (numl < -26) {
        numl += 26;
    }
    numl += 26;
}
cout << numl << endl;

cout << "\nThe precise way gives " << nums % 26 << ". Standardised gives " << (nums  % 26) + 26 << endl;
*/

 int shiftVal;//to ensure entry into the first loop instance 
 string message;
 string encrypt;
 string decrypt;

 cout <<"Select 1 or 2:\n1. Encrypt.\n2.Decrypt."<< endl;
     int choice;
     getChoice(choice);
     getShift(shiftVal);   
     
    if (choice == 1) {
        //shift value
    shiftVal = stdSV(shiftVal);    
    cout << "Enter the message to " << opt(choice) << ": ";
    cin.ignore();
    getline(cin, message);
    encrypt = caesarCypher(message, shiftVal);
    cout << "\nThe encrypt is : "<< encrypt << endl;
}
     
    else {
    shiftVal = -stdSV(shiftVal);
    cout << "Enter the message to " << opt(choice) << ": ";
    cin.ignore();
    getline (cin, message);
    cout << message;
    decrypt = caesarCypher(message, shiftVal);
    cout << " : " << decrypt;
    }
    return 0;
}

string opt (int choice) {
    if (choice == 1 ) {
        return "Encrypt";
    }
    return "Decrypt";
}

int stdSV (int shiftVal) {
    if (shiftVal < 0) {
        shiftVal = shiftVal % 26 + 26;
        return shiftVal;
    }
    else {
        shiftVal = shiftVal % 26;
    }
    return shiftVal;
}

string caesarCypher(string message, int shiftVal) {

 for (auto &character: message) {
    if (islower(static_cast<unsigned char>(character))) {
        int offset = character - 'a';
        offset = ((offset + shiftVal) % 26 + 26) % 26;
        character = offset + 'a';
    }
    else if (isupper(static_cast<unsigned char>(character))) {
        int offset = character - 'A';
        offset = ((offset + shiftVal) % 26 + 26) % 26;
        character = offset + 'A';
    }
}
 return message;
}

void getShift(int &shiftVal){
    while (true) {
        cout << "\nEnter the Shift Value: " ;
        if (!(cin >> shiftVal)) { //for (not num)
          cin.clear();
          cin.ignore(numeric_limits<streamsize>::max(), '\n');
          cout << "Invalid shift value.\n";
          continue;
        }
  
        if (int(shiftVal) != shiftVal) { //for (num not int)

          cout << "Invalid shift value(MUST be an integer).\n";

        }
        else {
            break;
        }
        if (shiftVal == 0) {
            shiftVal = 26;
        }
      
  }
}

void getChoice(int &choice) {
    while (choice != 1 && choice != 2 ) {
        if (!(cin >> choice)) {
           cin.clear();
           cin.ignore(numeric_limits<streamsize>::max(), '\n');
           cout << "\nInvalid input. Enter a number.\n";
           continue;
        }
        if (choice != 1 && choice != 2 ) {
           cout << "\nInvalid choice!\nEnter a number(1 or 2). : ";
        }
       }
      

}