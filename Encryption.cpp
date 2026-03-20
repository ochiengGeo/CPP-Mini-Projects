#include <iostream>
#include <string>
#include <cctype>
#include <sstream>
#include <iomanip>
#include <stdexcept>

using namespace std;

// ===== Function Declarations =====
int stdSV(int shiftVal);
string caesarCypher(string message, int shiftVal);

string xorCipher(const string& text, int key);
string repeatingXOR(const string& text, const string& key);

string toHex(const string& binaryData);
string fromHex(const string& hexString);

// ===== MAIN =====
int main(int argc, char* argv[]) {

    if (argc < 6) {
        cout << "Usage:\n";
        cout << "cryptool -c <cipher> -k <key> -e <message>\n";
        cout << "cryptool -c <cipher> -k <key> -d <message>\n\n";
        cout << "Ciphers:\ncaesar | xor | rxor\n";
        return 1;
    }

    string cipher;
    string keyStr;
    string message;
    string mode;

    // ===== Argument Parsing =====
    for (int i = 1; i < argc; i++) {
        string arg = argv[i];

        if (arg == "-c")
            cipher = argv[++i];

        else if (arg == "-k")
            keyStr = argv[++i];

        else if (arg == "-e") {
            mode = "encrypt";
            message = argv[++i];
        }

        else if (arg == "-d") {
            mode = "decrypt";
            message = argv[++i];
        }

        else if (arg == "--help") {
            cout << "Usage:\n";
            cout << "cryptool -c <cipher> -k <key> -e <message>\n";
            cout << "cryptool -c <cipher> -k <key> -d <message>\n\n";
            cout << "Ciphers:\ncaesar | xor | rxor\n";
            return 0;
        }
    }

    // ===== Caesar Cipher =====
    if (cipher == "caesar") {

        int keyInt = stoi(keyStr);
        int shift = stdSV(keyInt);

        if (mode == "decrypt")
            shift = -shift;

        message = caesarCypher(message, shift);
    }

    // ===== Single-byte XOR =====
    else if (cipher == "xor") {

        int keyInt = stoi(keyStr);

        if (mode == "encrypt") {
            message = xorCipher(message, keyInt);
            message = toHex(message);
        }
        else {
            message = fromHex(message);
            message = xorCipher(message, keyInt);
        }
    }

    // ===== Repeating-key XOR =====
    else if (cipher == "rxor") {

        if (mode == "encrypt") {
            message = repeatingXOR(message, keyStr);
            message = toHex(message);
        }
        else {
            message = fromHex(message);
            message = repeatingXOR(message, keyStr);
        }
    }

    else {
        cerr << "Unknown cipher.\n";
        return 1;
    }

    // ===== Output =====
    cout << message << endl;

    return 0;
}

// ===== FUNCTIONS =====

int stdSV(int shiftVal) {
    if (shiftVal < 0)
        return (shiftVal % 26 + 26);
    return shiftVal % 26;
}

string caesarCypher(string message, int shiftVal) {
    for (auto &c : message) {
        if (islower(static_cast<unsigned char>(c))) {
            int offset = c - 'a';
            offset = ((offset + shiftVal) % 26 + 26) % 26;
            c = offset + 'a';
        }
        else if (isupper(static_cast<unsigned char>(c))) {
            int offset = c - 'A';
            offset = ((offset + shiftVal) % 26 + 26) % 26;
            c = offset + 'A';
        }
    }
    return message;
}

string xorCipher(const string& text, int key) {
    string result;
    for (unsigned char c : text) {
        result.push_back(c ^ key);
    }
    return result;
}

string repeatingXOR(const string& text, const string& key) {
    string result;
    result.reserve(text.length());

    for (size_t i = 0; i < text.length(); i++) {
        result.push_back(text[i] ^ key[i % key.length()]);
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

string fromHex(const string& hexString) {
    if (hexString.length() % 2 != 0)
        throw invalid_argument("Invalid hex length");

    string binary;

    for (size_t i = 0; i < hexString.length(); i += 2) {
        string byteString = hexString.substr(i, 2);
        unsigned char byte =
            static_cast<unsigned char>(stoi(byteString, nullptr, 16));
        binary.push_back(byte);
    }

    return binary;
}