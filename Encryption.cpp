
#include <iostream>
#include <limits>
#include <string>
#include <cctype>
#include <iomanip>
#include <sstream>
#include <stdexcept>
using namespace std;

string opt (int choice);
int stdSV (int shiftVal); //ensures shift value is always a positive integer
string caesarCypher (string message, int ShiftVal);
void getShift(int &shiftVal);
void getChoice(int &choice);

string xorCipher(const string& text, int key);
string toHex(const string& binaryData);
string fromHex(const string& hexString);
void getKey(int& key);


int main () {

 int option = 0;
 int key;
 int shiftVal;//to ensure entry into the first loop instance 
 string message;
 string encrypt;
 string decrypt;
cout << "Select a Cypher:\n1. Caesar Cypher.\n2. XOR Cypher.\n";

while (option != 1 && option != 2 ) {
    if (!(cin >> option)) {
       cin.clear();
       cin.ignore(numeric_limits<streamsize>::max(), '\n');
       cout << "\nInvalid input. Enter a number.\n";
       continue;
    }
    if (option != 1 && option != 2 ) {
       cout << "\nInvalid choice!\nEnter a number(1 or 2). : ";
    }
   }

   if (option == 1) {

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
}
else {
    cout <<"\nSelect 1 or 2:\n1. Encrypt.\n2. Decrypt."<< endl;
    int choice;
    getChoice(choice);
    getKey(key);   
    
   if (choice == 1) {

       //shift value
   cout << "Enter the message to " << opt(choice) << ": ";
   cin.ignore();
   getline(cin, message);
   string hexa = xorCipher(message, key);
   hexa = toHex(hexa);

   cout << "\nThe encrypt in 0x is : "<< hexa << endl;
}
  else {
    cout << "Enter the message to " << opt(choice) << ": ";
    cin.ignore();
    getline(cin, message);
    string bina = fromHex(message);
     bina = xorCipher(bina, key);
 
    cout << "\nThe decrypt in 0x is : "<< bina << endl;
  }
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

            break;
      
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

string xorCipher(const string& text, int key) {
    string result;

    for (unsigned char c : text) {
        c ^= key;
        result.push_back(c);
    }

    return result;
}



string toHex(const string& binaryData) {
        stringstream ss;
    
        for (unsigned char c : binaryData) {
            ss << hex << setw(2) << setfill('0') << (int)c;
        }
    
        return ss.str();
    }


void getKey(int& key) {

    cout << "\nEnter the key : " << endl;
    while (true) {
        if (!(cin >> key)) {
           cin.clear();
           cin.ignore(numeric_limits<streamsize>::max(), '\n');
           cout << "\nInvalid input. Enter a number.\n";
           continue;
        }
        if (key < 0 || key > 255) {
            cout << "Key must be between 0 and 255.\n";
            continue;
        }
        break;
}
}


  string fromHex(const string& hexString) {
    if (hexString.length() % 2 != 0) {
        throw invalid_argument("Invalid hex length");
    }

    string binary;

    for (size_t i = 0; i < hexString.length(); i += 2) {
        string byteString = hexString.substr(i, 2);
        unsigned char byte = static_cast<unsigned char>(stoi(byteString, nullptr, 16));
        binary.push_back(byte);
    }

    return binary;
}
