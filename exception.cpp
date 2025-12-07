#include <iostream> 
#include <iomanip> 
using namespace std; 
int gradePoint(char g) { 
if(g=='O' || g=='o') return 10; 
if(g=='A' || g=='a') return 9; 
if(g=='B' || g=='b') return 8; 
if(g=='C' || g=='c') return 7; 
if(g=='D' || g=='d') return 6; 
return 0; 
} 
class vybhav_10187 { 
public: 
string grades[5]; 
int gp[5]; 
 
    double cgpa; 
 
    vybhav_10187() {} 
 
    vybhav_10187(string g[]) { 
        for(int i=0;i<5;i++) grades[i] = g[i]; 
    } 
 
    void calculate() { 
        for(int i=0;i<5;i++) gp[i] = gradePoint(grades[i][0]); 
        double sum = 0; 
        for(int i=0;i<5;i++) sum += gp[i]; 
        cgpa = sum / 5.0; 
    } 
 
    void display() { 
        cout << "----------------------------------------------\n"; 
        cout << "Sub  Grade  GradePoint\n"; 
        cout << "----------------------------------------------\n"; 
        for(int i=0;i<5;i++) { 
            cout << i+1 << setw(7) << grades[i] << setw(10) << gp[i] << "\n"; 
        } 
        cout << "----------------------------------------------\n"; 
        cout << "Overall CGPA = " << cgpa << "\n"; 
        cout << "----------------------------------------------\n"; 
    } 
}; 
 
class Encapsulated { 
private: 
    string grades[5]; 
public: 
    void setGrades() { 
        for(int i=0;i<5;i++) cin >> grades[i]; 
    } 
    string* getGrades() { return grades; } 
}; 
 
class FriendDemo { 
private: 
    string g[5]; 
public: 
    void input() { 
        for(int i=0;i<5;i++) cin >> g[i]; 
    } 
    friend void showFriend(FriendDemo f); 
}; 
void showFriend(FriendDemo f) { 
 
    for(int i=0;i<5;i++) cout << f.g[i] << " "; 
    cout << endl; 
} 
 
class Base { 
public: 
    string g[5]; 
    void get() { 
        for(int i=0;i<5;i++) cin >> g[i]; 
    } 
}; 
class Derived : public Base { 
public: 
    int gp[5]; 
    double cgpa; 
    void calc() { 
        for(int i=0;i<5;i++) gp[i] = gradePoint(g[i][0]); 
        double sum = 0; 
        for(int i=0;i<5;i++) sum += gp[i]; 
        cgpa = sum / 5.0; 
    } 
    void print() { 
        cout << "CGPA = " << cgpa << endl; 
    } 
}; 
 
class PolyNoVirtual { 
public: 
    void show() { 
        cout << "Non-Virtual Polymorphism Running\n"; 
    } 
}; 
class PolyChild : public PolyNoVirtual { 
public: 
    void show() { 
        cout << "Child Override Without Virtual\n"; 
    } 
}; 
 
class PolyVirtual { 
public: 
    virtual void show() { 
        cout << "Virtual Poly Base\n"; 
    } 
}; 
class PolyVirtualChild : public PolyVirtual { 
public: 
    void show() { 
 
        cout << "Virtual Poly Child\n"; 
    } 
}; 
 
template<class T> 
class TemplateGrade { 
public: 
    T g[5]; 
    int gp[5]; 
    double cgpa; 
    void calc() { 
        for(int i=0;i<5;i++) gp[i] = gradePoint(g[i][0]); 
        double sum = 0; 
        for(int i=0;i<5;i++) sum += gp[i]; 
        cgpa = sum / 5.0; 
    } 
    void print() { 
        cout << "CGPA = " << cgpa << endl; 
    } 
}; 
 
int main() { 
    int ch; 
    cout << "MENU\n"; 
    cout << "1. Class & Object\n"; 
    cout << "2. Constructor\n"; 
    cout << "3. Constructor Overloading\n"; 
    cout << "4. Encapsulation\n"; 
    cout << "5. Friend Function\n"; 
    cout << "6. Inheritance\n"; 
    cout << "7. Polymorphism (No Virtual)\n"; 
    cout << "8. Polymorphism (Virtual)\n"; 
    cout << "9. Templates\n"; 
    cout << "10. Complete CGPA Program\n"; 
    cin >> ch; 
 
    if(ch==1) { 
        vybhav_10187 v; 
        for(int i=0;i<5;i++) cin >> v.grades[i]; 
        v.calculate(); 
        v.display(); 
    } 
    else if(ch==2) { 
        string g[5]; 
        for(int i=0;i<5;i++) cin >> g[i]; 
        vybhav_10187 v(g); 
        v.calculate(); 
        v.display(); 
 
    } 
    else if(ch==3) { 
        string g[5]; 
        for(int i=0;i<5;i++) cin >> g[i]; 
        vybhav_10187 v1; 
        vybhav_10187 v2(g); 
        v2.calculate(); 
        v2.display(); 
    } 
    else if(ch==4) { 
        Encapsulated e; 
        e.setGrades(); 
        vybhav_10187 v; 
        for(int i=0;i<5;i++) v.grades[i] = e.getGrades()[i]; 
        v.calculate(); 
        v.display(); 
    } 
    else if(ch==5) { 
        FriendDemo f; 
        f.input(); 
        showFriend(f); 
    } 
    else if(ch==6) { 
        Derived d; 
        d.get(); 
        d.calc(); 
        d.print(); 
    } 
    else if(ch==7) { 
        PolyNoVirtual *p = new PolyChild(); 
        p->show(); 
    } 
    else if(ch==8) { 
        PolyVirtual *p = new PolyVirtualChild(); 
        p->show(); 
    } 
    else if(ch==9) { 
        TemplateGrade<string> t; 
        for(int i=0;i<5;i++) cin >> t.g[i]; 
        t.calc(); 
        t.print(); 
    } 
    else if(ch==10) { 
        vybhav_10187 v; 
        for(int i=0;i<5;i++) cin >> v.grades[i]; 
        v.calculate(); 
        v.display(); 
    } 
 
 
    return 0;}