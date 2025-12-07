#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

class Student {
public:
    string name;
    string roll;
    vector<int> marks;

    // Taking all inputs from user
    void input() {
        cout << "Enter Student Name: ";
        cin >> ws;
        getline(cin, name);

        cout << "Enter Roll Number (15 characters): ";
        cin >> ws;
        getline(cin, roll);
        
        if (roll.length() > 15) {
            cout << "Roll number should be maximum 15 characters. Truncating...\n";
            roll = roll.substr(0, 15);
        }

        int n;
        do {
            cout << "Enter number of subjects (minimum 5): ";
            cin >> n;
            if (n < 5) {
                cout << "Please enter at least 5 subjects!\n";
            }
        } while (n < 5);
        cin.ignore();

        marks.resize(n);
        cout << "Enter marks for " << n << " subjects (0-100):\n";
        for (int i = 0; i < n; i++) {
            cout << "Subject " << (i+1) << ": ";
            cin >> marks[i];
        }
    }

    // Calculate percentage
    float getPercentage() {
        int sum = 0;
        for (int m : marks) {
            sum += m;
        }
        return (sum * 100.0) / (marks.size() * 100.0);
    }

    // Convert percentage to Grade
    char getGrade(float p) {
        if (p >= 90) return 'S';
        else if (p >= 80) return 'A';
        else if (p >= 70) return 'B';
        else if (p >= 60) return 'C';
        else if (p >= 50) return 'D';
        return 'F';
    }

    // Grade to CGPA
    float gradeToCGPA(char g) {
        switch (g) {
            case 'S': return 10;
            case 'A': return 9;
            case 'B': return 8;
            case 'C': return 7;
            case 'D': return 6;
            default : return 0;
        }
    }

    // Display result
    void display() {
        float perc = getPercentage();
        char grade = getGrade(perc);
        float cgpa = gradeToCGPA(grade);

        cout << "\n--------- RESULT ---------\n";
        cout << "Name       : " << name << endl;
        cout << "Roll No.   : " << roll << endl;
        cout << "Percentage : " << perc << "%" << endl;
        cout << "Grade      : " << grade << endl;
        cout << "CGPA       : " << cgpa << endl;
        cout << "---------------------------\n";
    }

    // Display in list format
    void displayInList() {
        float perc = getPercentage();
        char grade = getGrade(perc);
        float cgpa = gradeToCGPA(grade);
        cout << left << setw(15) << name << setw(10) << roll 
             << setw(12) << perc << setw(8) << grade << setw(8) << cgpa << endl;
    }
};

int main() {
    vector<Student> students;
    int choice;

    while (true) {
        cout << "\n===== GRADING SYSTEM MENU =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students (List View)\n";
        cout << "3. Display Student Result\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            Student s;
            s.input();
            students.push_back(s);
            cout << "Student added successfully!\n";
        }
        else if (choice == 2) {
            if (students.empty()) {
                cout << "No students added yet!\n";
            } else {
                cout << "\n===== ALL STUDENTS =====\n";
                cout << left << setw(15) << "Name" << setw(10) << "Roll No" 
                     << setw(12) << "Percentage" << setw(8) << "Grade" << setw(8) << "CGPA" << endl;
                cout << "============================================================\n";
                for (auto &s : students) {
                    s.displayInList();
                }
            }
        }
        else if (choice == 3) {
            if (students.empty()) {
                cout << "No students added yet!\n";
            } else {
                string roll;
                cout << "Enter Roll Number to display result: ";
                cin >> ws;
                getline(cin, roll);
                bool found = false;
                for (auto &s : students) {
                    if (s.roll == roll) {
                        s.display();
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    cout << "Student with roll number " << roll << " not found!\n";
                }
            }
        }
        else if (choice == 4) {
            cout << "Thank you for using Grading System!\n";
            break;
        }
        else {
            cout << "Invalid choice! Please try again.\n";
        }
    }

    return 0;
}
