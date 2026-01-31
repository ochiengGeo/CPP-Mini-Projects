#include <iostream>
#include <cmath>
using namespace std;
//Condenesed Quadratic Equation Solver

int main () {
    double a, b, c, root1, root2, disc;

cout << "\n===================================\n";
cout << "      Quadratic Equation Solver    \n";
cout << "===================================\n";
cout << "\nEnter coefficients a, b and c: \n";

do
{
cout << "\nEnter a: ";
cin >> a;
if (a == 0)
    cout << "Coefficient 'a' cannot be zero. Please enter a non-zero value.\n";
} while (a == 0);

cout << "Enter b: ";
cin >> b;
cout << "Enter c: ";
cin >> c;
disc = b*b - 4*a*c;
cout << "\n";

if (disc < 0) {
cout << "Roots are complex numbers.\n";
return 1;
  }

  root1 = (-b + sqrt(disc)) / (2*a);
  root2 = (-b - sqrt(disc)) / (2*a);

    cout << "Root 1 = " << root1 << "\n";
    cout << "Root 2 = " << root2 << "\n\n";

    cout << "\n===================================\n";


  return 0;
}