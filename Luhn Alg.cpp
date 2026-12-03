//Start from the rightmost digit (excluding the check digit if separate)
//Double every second digit from right to left
//If doubling results in a two-digit number, add those digits together (or subtract 9)
//Sum all the digits (both doubled and undoubled)
//Check if the total modulo 10 equals 0 - if yes, the number is valid

#include <iostream>
#include <string>

using namespace std;

int sumCard (std::string card);

int main () {
std:: string cardNumber;

cout << "Enter the Card Number to validate: \n";
cin >> cardNumber;
int result = sumCard(cardNumber);


if (result % 10  == 0) {
    cout << "Your card with number " << cardNumber << " is Valid";
}
else {
    cout << "Your card with number " << cardNumber << " is not Valid";
}


    return 0;
}



int sumCard (std:: string cardNumber) {
    bool alternate = false;
    int sum = 0;

    for (int i = cardNumber.length() - 1;  i >= 0; i--) {
        int digit = cardNumber[i] - '0';

        if (alternate) {
        digit *= 2;
            if (digit > 9) {
                digit = digit - 9;  // Same as adding the two digits
            }
        }
        sum += digit;

        alternate = !alternate;

    }
    return sum;
}