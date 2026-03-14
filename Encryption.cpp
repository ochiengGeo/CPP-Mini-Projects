
#include <iostream>
#include <limits>
#include <string>
#include <cctype>
#include <iomanip>
#include <sstream>
#include <stdexcept>
using namespace std;

string encMethod(int option);

string opt (int choice);
int stdSV (int shiftVal); //ensures shift value is always a positive integer
string caesarCypher (string message, int ShiftVal);
void getShift(int &shiftVal);
void getChoice(int &choice);

string xorCipher(const string& text, int key);
string toHex(const string& binaryData);
string fromHex(const string& hexString);
void getKey(int& key);

string repeatingXOR(const string& text, const string& key);
void getStringKey(string &key);


int main () {

 int option = 0;
 int key;
 int shiftVal;//to ensure entry into the first loop instance 
 string message;
 string encrypt;
 string decrypt;
cout << "Select a Cypher:\n1. Caesar Cypher.\n2. XOR Cypher.\n3. Repeating-key XOR cypher\n";

while (option != 1 && option != 2 && option != 3 ) {
    if (!(cin >> option)) {
       cin.clear();
       cin.ignore(numeric_limits<streamsize>::max(), '\n');
       cout << "\nInvalid input. Enter a number.\n";
       continue;
    }
    if (option != 1 && option != 2 && option != 3 ) {
       cout << "\nInvalid choice!\nEnter a number(1 or 2). : ";
    }
   }
   cout <<"\nSelect 1 or 2:\n1. Encrypt.\n2. Decrypt."<< endl;
   int choice;
   getChoice(choice);
   cout << "\nEnter the message to " << opt(choice) << ": ";
   cin.ignore();
   getline(cin, message);
   
   if (option == 1) {
     getShift(shiftVal);   
     
    if (choice == 1) {
        //shift value
    shiftVal = stdSV(shiftVal);
    message = caesarCypher(message, shiftVal);
}
     
    else {
    shiftVal = -stdSV(shiftVal);
    message = caesarCypher(message, shiftVal);
    }
    cout << "The "<< opt(choice) <<" by "<< encMethod(option) << "is: " << message << endl;
}
   else if (option == 2) {
    getKey(key);   
    
   if (choice == 1) {

       //shift value
   message = xorCipher(message, key);
   message = toHex(message);
}
  else {
    string message = fromHex(message);
     message = xorCipher(message, key);
  }
  cout << "The "<< opt(choice) <<" by "<< encMethod(option) << "is: " << message << endl;
       }
       
   else {
    string repKey;
    getStringKey(repKey);
    if (choice == 1) {
        message = repeatingXOR(message, repKey);
        message = toHex(message);        
    }
    else {
        message = fromHex(message);
        message = repeatingXOR(message, repKey);
    }
    cout << "\nThe "<< opt(choice) <<" by "<< encMethod(option) << "is: " << message << endl;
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

string repeatingXOR(const string& text, const string& key) {

    string result = "";
    // Pre-allocate memory for efficiency
    result.reserve(text.length());

    for (size_t i = 0; i < text.length(); ++i) {
        // Identify the current key character by wrapping around using modulo
        char keyChar = key[i % key.length()];
        
        // Perform XOR and append the resulting byte to the string
        result.push_back(text[i] ^ keyChar);
    }

    return result;
}

string encMethod(int option) {
    if (option == 1 ) {
        return "Caesar Cypher ";
    }
    else if (option == 2) {
        return "Single Byte XOR Cypher ";
    }
    return "Repeating-Key XOR Cypher ";
}
void getStringKey(string &key) {
    while (true)
    {
        cout << "Enter the Key: ";
        getline(cin, key);
        if (key.empty()) {
            cout << "Can't use an empty key!: \n";
            continue;
        }
        break;
    }
    
}