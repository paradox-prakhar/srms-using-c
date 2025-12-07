#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// Function Template 1: Generic grade calculation
template <typename T>
char calculateGrade(T marks) {
    if (marks >= 90) return 'O';
    else if (marks >= 80) return 'A';
    else if (marks >= 70) return 'B';
    else if (marks >= 60) return 'C';
    else if (marks >= 50) return 'D';
    else return 'F';
}

// Function Template 2: Find maximum
template <typename T>
T findMax(T a, T b) {
    return (a > b) ? a : b;
}

// Function Template 3: Calculate average
template <typename T>
T calculateAverage(T arr[], int n) {
    T sum = 0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
    return sum / n;
}

// Function Template 4: Display array
template <typename T>
void displayArray(T arr[], int n, string label) {
    cout << label << ": ";
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

// Class Template: Generic Student Record
template <typename T>
class StudentRecord {
private:
    string name;
    string rollNumber;
    T marks[5];
    int numSubjects;
    T cgpa;
    char grade;
    
public:
    StudentRecord(string n = "", string r = "", T m[] = nullptr, int num = 0) {
        name = n;
        rollNumber = r;
        numSubjects = num;
        if (m != nullptr) {
            for (int i = 0; i < num; i++) {
                marks[i] = m[i];
            }
            calculateResult();
        }
    }
    
    void calculateResult() {
        T total = 0;
        for (int i = 0; i < numSubjects; i++) {
            total += marks[i];
        }
        T average = total / numSubjects;
        cgpa = average / 10.0;
        grade = calculateGrade(cgpa * 10);
    }
    
    void displayInfo() {
        cout << "\n===== Student Record =====" << endl;
        cout << "Name: " << name << endl;
        cout << "Roll Number: " << rollNumber << endl;
        cout << "Subjects: " << numSubjects << endl;
        cout << "Marks: ";
        for (int i = 0; i < numSubjects; i++) {
            cout << fixed << setprecision(2) << marks[i] << " ";
        }
        cout << endl;
        cout << "CGPA: " << fixed << setprecision(2) << cgpa << endl;
        cout << "Grade: " << grade << endl;
        cout << "==========================" << endl;
    }
    
    T getCGPA() { return cgpa; }
    string getName() { return name; }
    char getGrade() { return grade; }
};

// Class Template with Multiple Parameters
template <typename T1, typename T2>
class GradeReport {
private:
    T1 studentId;
    T2 score;
    string semester;
    
public:
    GradeReport(T1 id, T2 sc, string sem) {
        studentId = id;
        score = sc;
        semester = sem;
    }
    
    void display() {
        cout << "Student ID: " << studentId 
             << " | Semester: " << semester 
             << " | Score: " << fixed << setprecision(2) << score << endl;
    }
    
    T2 getScore() { return score; }
};

// Template Class for Managing Multiple Students
template <typename T>
class StudentDatabase {
private:
    StudentRecord<T> *students[100];
    int count;
    
public:
    StudentDatabase() {
        count = 0;
    }
    
    void addStudent(StudentRecord<T> *s) {
        if (count < 100) {
            students[count++] = s;
            cout << "Student added successfully!" << endl;
        } else {
            cout << "Database full!" << endl;
        }
    }
    
    StudentRecord<T>* findTopper() {
        if (count == 0) return nullptr;
        
        StudentRecord<T> *topper = students[0];
        for (int i = 1; i < count; i++) {
            if (students[i]->getCGPA() > topper->getCGPA()) {
                topper = students[i];
            }
        }
        return topper;
    }
    
    T calculateClassAverage() {
        if (count == 0) return 0;
        
        T total = 0;
        for (int i = 0; i < count; i++) {
            total += students[i]->getCGPA();
        }
        return total / count;
    }
    
    void displayAll() {
        cout << "\n========== ALL STUDENTS ==========" << endl;
        for (int i = 0; i < count; i++) {
            students[i]->displayInfo();
        }
        cout << "==================================" << endl;
    }
    
    void displayGradeDistribution() {
        int gradeCount[6] = {0}; // O, A, B, C, D, F
        
        for (int i = 0; i < count; i++) {
            char g = students[i]->getGrade();
            switch(g) {
                case 'O': gradeCount[0]++; break;
                case 'A': gradeCount[1]++; break;
                case 'B': gradeCount[2]++; break;
                case 'C': gradeCount[3]++; break;
                case 'D': gradeCount[4]++; break;
                case 'F': gradeCount[5]++; break;
            }
        }
        
        cout << "\n--- Grade Distribution ---" << endl;
        cout << "O Grade: " << gradeCount[0] << endl;
        cout << "A Grade: " << gradeCount[1] << endl;
        cout << "B Grade: " << gradeCount[2] << endl;
        cout << "C Grade: " << gradeCount[3] << endl;
        cout << "D Grade: " << gradeCount[4] << endl;
        cout << "F Grade: " << gradeCount[5] << endl;
    }
    
    int getCount() { return count; }
};

// Template Specialization for integer grades
template <>
class StudentRecord<int> {
private:
    string name;
    string rollNumber;
    int marks[5];
    int numSubjects;
    float cgpa;
    char grade;
    
public:
    StudentRecord(string n = "", string r = "", int m[] = nullptr, int num = 0) {
        name = n;
        rollNumber = r;
        numSubjects = num;
        if (m != nullptr) {
            for (int i = 0; i < num; i++) {
                marks[i] = m[i];
            }
            calculateResult();
        }
    }
    
    void calculateResult() {
        int total = 0;
        for (int i = 0; i < numSubjects; i++) {
            total += marks[i];
        }
        float average = static_cast<float>(total) / numSubjects;
        cgpa = average / 10.0;
        grade = calculateGrade(static_cast<int>(average));
    }
    
    void displayInfo() {
        cout << "\n===== Student Record (Integer) =====" << endl;
        cout << "Name: " << name << endl;
        cout << "Roll Number: " << rollNumber << endl;
        cout << "Subjects: " << numSubjects << endl;
        cout << "Marks: ";
        for (int i = 0; i < numSubjects; i++) {
            cout << marks[i] << " ";
        }
        cout << endl;
        cout << "CGPA: " << fixed << setprecision(2) << cgpa << endl;
        cout << "Grade: " << grade << endl;
        cout << "====================================" << endl;
    }
    
    float getCGPA() { return cgpa; }
    string getName() { return name; }
    char getGrade() { return grade; }
};

int main() {
    cout << "=== Templates Demonstration ===" << endl;
    
    // 1. Function Templates
    cout << "\n--- FUNCTION TEMPLATES ---" << endl;
    
    float fmark;
    int imark;
    
    cout << "Enter marks (float) for grade calculation: ";
    cin >> fmark;
    cout << "Grade for " << fmark << ": " << calculateGrade(fmark) << endl;
    
    cout << "Enter marks (int) for grade calculation: ";
    cin >> imark;
    cout << "Grade for " << imark << ": " << calculateGrade(imark) << endl;
    
    float a, b;
    cout << "Enter two numbers to find max (float): ";
    cin >> a >> b;
    cout << "Max of " << a << " and " << b << ": " << findMax(a, b) << endl;
    
    int numSubjects;
    cout << "\nEnter number of subjects (max 5): ";
    cin >> numSubjects;
    
    float floatMarks[5];
    cout << "Enter marks (float) for " << numSubjects << " subjects: ";
    for (int i = 0; i < numSubjects; i++) {
        cin >> floatMarks[i];
    }
    cout << "Average (float): " << calculateAverage(floatMarks, numSubjects) << endl;
    displayArray(floatMarks, numSubjects, "Float Marks");
    
    int intMarks[5];
    cout << "Enter marks (int) for " << numSubjects << " subjects: ";
    for (int i = 0; i < numSubjects; i++) {
        cin >> intMarks[i];
    }
    cout << "Average (int): " << calculateAverage(intMarks, numSubjects) << endl;
    displayArray(intMarks, numSubjects, "Integer Marks");
    
    // 2. Class Template with float
    cout << "\n--- CLASS TEMPLATE (Float) ---" << endl;
    string name;
    string roll;
    
    cout << "Enter student name: ";
    cin.ignore();
    getline(cin, name);
    cout << "Enter roll number (15 characters): ";
    cin >> roll;
    cout << "Number of subjects (max 5): ";
    cin >> numSubjects;
    float marks1[5];
    cout << "Enter marks: ";
    for (int i = 0; i < numSubjects; i++) {
        cin >> marks1[i];
    }
    StudentRecord<float> s1(name, roll, marks1, numSubjects);
    s1.displayInfo();
    
    cout << "\nEnter second student details:" << endl;
    cout << "Name: ";
    cin.ignore();
    getline(cin, name);
    cout << "Roll number (15 characters): ";
    cin >> roll;
    cout << "Number of subjects (max 5): ";
    cin >> numSubjects;
    float marks2[5];
    cout << "Enter marks: ";
    for (int i = 0; i < numSubjects; i++) {
        cin >> marks2[i];
    }
    StudentRecord<float> s2(name, roll, marks2, numSubjects);
    s2.displayInfo();
    
    // 3. Class Template with int (specialized)
    cout << "\n--- CLASS TEMPLATE (Integer - Specialized) ---" << endl;
    cout << "Enter student name: ";
    cin.ignore();
    getline(cin, name);
    cout << "Enter roll number (15 characters): ";
    cin >> roll;
    cout << "Number of subjects (max 5): ";
    cin >> numSubjects;
    int marks3[5];
    cout << "Enter marks: ";
    for (int i = 0; i < numSubjects; i++) {
        cin >> marks3[i];
    }
    StudentRecord<int> s3(name, roll, marks3, numSubjects);
    s3.displayInfo();
    
    // 4. Class Template with Multiple Parameters
    cout << "\n--- MULTIPLE TEMPLATE PARAMETERS ---" << endl;
    int id;
    float score;
    string semester;
    
    cout << "Enter student ID (int): ";
    cin >> id;
    cout << "Enter score (float): ";
    cin >> score;
    cout << "Enter semester: ";
    cin.ignore();
    getline(cin, semester);
    GradeReport<int, float> report1(id, score, semester);
    report1.display();
    
    string courseCode;
    double dScore;
    cout << "\nEnter course code (string): ";
    getline(cin, courseCode);
    cout << "Enter score (double): ";
    cin >> dScore;
    cout << "Enter semester: ";
    cin.ignore();
    getline(cin, semester);
    GradeReport<string, double> report2(courseCode, dScore, semester);
    report2.display();
    
    // 5. Template Class for Database
    cout << "\n--- STUDENT DATABASE (Template) ---" << endl;
    StudentDatabase<float> database;
    
    database.addStudent(&s1);
    database.addStudent(&s2);
    
    cout << "\nEnter third student details for database:" << endl;
    cout << "Name: ";
    cin.ignore();
    getline(cin, name);
    cout << "Roll number (15 characters): ";
    cin >> roll;
    cout << "Number of subjects (max 5): ";
    cin >> numSubjects;
    float marks4[5];
    cout << "Enter marks: ";
    for (int i = 0; i < numSubjects; i++) {
        cin >> marks4[i];
    }
    StudentRecord<float> s4(name, roll, marks4, numSubjects);
    database.addStudent(&s4);
    
    database.displayAll();
    
    cout << "\n--- DATABASE STATISTICS ---" << endl;
    cout << "Total Students: " << database.getCount() << endl;
    cout << "Class Average CGPA: " << fixed << setprecision(2) 
         << database.calculateClassAverage() << endl;
    
    StudentRecord<float>* topper = database.findTopper();
    if (topper != nullptr) {
        cout << "\nClass Topper: " << topper->getName() 
             << " (CGPA: " << topper->getCGPA() << ")" << endl;
    }
    
    database.displayGradeDistribution();
    
    return 0;
}