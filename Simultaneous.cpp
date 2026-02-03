# include <iostream>

//3x+5y = 1 and x+5y = −3

using namespace std;
double solveSimultaneousX(double a, double b, double c, double d, double e, double f);
double solveSimultaneousY(double a, double b, double c, double d, double e, double f);
int main() {
    int a, b, c, d, e, f;

    cout << "Enter the co-efficients: \n";
    cout << "Enter a:\n";
    cin >> a;
    cout << "Enter b:\n";
    cin >> b;
    cout << "Enter c:\n";
    cin >> c;
    cout << "Enter d:\n";
    cin >> d;
    cout << "Enter e:\n";
    cin >> e;
    cout << "Enter f:\n";
    cin >> f;

    double x = solveSimultaneousX(a, b, c, d, e, f);
    double y = solveSimultaneousY(a, b, c, d, e, f);

    /*  if (a * d - b * c != 0 ) {
        */

    cout << "\n\n===================================\n";
        cout << "For your System: \n";


        cout << "\n" << "x = " << x << " |" << " y = " << y << "\n";

    return 0;
}

double solveSimultaneousX(double a, double b, double c, double d, double e, double f) {
    if ((a*d) - (b*c) == 0) {
        cout << "Your System is inconsistent.\n";
        return 1;
    }
    double x = (e * d - b * f) / ( a * d - b * c);
    return x;
}

double solveSimultaneousY(double a, double b, double c, double d, double e, double f) {

    double y = (a * f - c * e) / (a * d - b * c);
    return y;
}

