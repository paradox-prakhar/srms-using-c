
#include <iostream>
#include <string>
using namespace std;

class Book {
private:
    string title;
    string author;
    int copies;

public:
    Book() {
        title = "Unknown";
        author = "Unknown";
        copies = 0;
    }

    Book(string t, string a, int c) {
        title = t;
        author = a;
        copies = c;
    }

    Book(const Book &b) {
        title = b.title;
        author = b.author;
        copies = b.copies;
        cout << "Copy Constructor Called!" << endl;
    }

    Book operator + (const Book &b) {
        Book temp;
        temp.title = title;
        temp.author = author;
        temp.copies = copies + b.copies;
        return temp;
    }

    Book& operator = (const Book &b) {
        if (this != &b) {
            title = b.title;
            author = b.author;
            copies = b.copies;
        }
        cout << "Assignment Operator Called!" << endl;
        return *this;
    }

    void showDetails() {
        cout << "\nBook Title  : " << title;
        cout << "\nAuthor      : " << author;
        cout << "\nCopies      : " << copies << endl;
    }
};

int main() {
    Book b1("Data Structures", "Narasimha Karumanchi", 5);
    Book b2("Data Structures", "Narasimha Karumanchi", 3);

    b1.showDetails();
    b2.showDetails();

    Book b3 = b1 + b2;
    b3.showDetails();

    Book b4 = b3;
    b4.showDetails();

    Book b5;
    b5 = b1;
    b5.showDetails();

    return 0;
}
