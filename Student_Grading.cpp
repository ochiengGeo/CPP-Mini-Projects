//
// Created by Leonseuse on 2/9/2026.

#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

class StudentGrade {
    private:
    string name;
    double score;

    public:
    StudentGrade(string name, double Score) {
        this->name = name;
        this->score = Score;

    }
    void setScore(double newScore) {
        if (newScore <= 100) {
            score = newScore;
        }
        else {
            cout << "Invalid score! Must be between 0 and 100.\n";
        }
    }

   double getScore() {
        return score;
    }

    char getLetterGrade() {
        if (score >= 90 && score <= 100) {
            return 'A';
        }
       else if (score >= 80 && score <= 89) {
            return 'B';
        }
       else if (score >= 70 && score <= 79) {
            return 'C';
        }
       else if (score >= 60 && score <= 69) {
           return 'D';
       }
        else {
            return 'F';
        }
    }

    void print() {
        cout << fixed << setprecision(1);
        cout << name << ": " << getScore() << " (" << getLetterGrade() << ")\n";
    }

};

int main() {
StudentGrade S1("Alice", 92.0);
    S1.print();
    S1.setScore(78.5);
    S1.print();
    S1.setScore(150);
    S1.print();
    cout << "\n";
    return 0;
}
