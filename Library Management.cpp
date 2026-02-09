#include <iostream>
#include <iomanip>

using namespace std;

class Book {
    private:
    string title;
    string author;
    bool isCheckedOut;
    int daysOverdue;
    double fineAmount;

    public:
    Book (string title, string author) {
       this->title = title;
       this->author = author; 
       isCheckedOut = false;
       daysOverdue = 0;

    }

    bool checkOut() {
        isCheckedOut = true;
        return isCheckedOut;
    }

    string availability () {
        if (isCheckedOut) {
        return "Checked Out";
    }
    else {
        return "Available";
    }
}

    void returnBook(int daysLate) {
        daysOverdue += daysLate;
        if (daysLate < 0) { 
            cout << "Invalid number of days!\n";
        }
        else {
        isCheckedOut = false;
        }
    }

    double calculateFine() {
        if (daysOverdue <= 7 ) { 
            fineAmount = 0.5 * daysOverdue;
         }
        else if (daysOverdue > 7 ) { 
            int remnant = daysOverdue - 7;
            fineAmount = 0.5 * 7 + remnant;
         }
        else { fineAmount = 0;}
        return fineAmount;
    }



    void print() {
        stringstream ss;
        ss << fixed << setprecision(2) << calculateFine();
        string twoDp = ss.str();
       string toString = to_string(calculateFine());
        cout << "\"" << title << "\" by " << author << " - " << availability() << (daysOverdue > 0 ? " | Fine: $" : "\n") << (daysOverdue > 0 ? twoDp : "");
    }
    
};

int main () {
    cout << "\n";
Book b1("1984", "George Orwell");
     b1.print();
     b1.checkOut();
     b1.print();
     b1.returnBook(10);
     b1.print();


     cout << "\n";
Book b2("The Hobbit", "J.R.R. Tolkien");
     b2.checkOut();
     b2.returnBook(3);
     b2.print(); 

    return 0;
}
