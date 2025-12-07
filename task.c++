#include <iostream>
#include <string>
#include <limits>
using namespace std;

void readPersonal(string &name, string &dob, int &age, string &address) {
    getline(cin, name);
    if(name.size() == 0) getline(cin, name);
    cout << "Enter Date of Birth (DD-MM-YYYY): ";
    getline(cin, dob);
    cout << "Enter Age: ";
    while(!(cin >> age)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Enter Age: "; }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Address: ";
    getline(cin, address);
}

void displayPlain(const string &name, const string &dob, int age, const string &address) {
    cout << "Name: " << name << '\n';
    cout << "Date of Birth: " << dob << '\n';
    cout << "Age: " << age << '\n';
    cout << "Address: " << address << '\n';
}

template <typename T1, typename T2, typename T3, typename T4>
class PersonTemplate {
public:
    T1 name;
    T2 dob;
    T3 age;
    T4 address;
    PersonTemplate(const T1 &n, const T2 &d, const T3 &a, const T4 &addr)
        : name(n), dob(d), age(a), address(addr) {}
    void display() const {
        cout << "Name: " << name << '\n';
        cout << "Date of Birth: " << dob << '\n';
        cout << "Age: " << age << '\n';
        cout << "Address: " << address << '\n';
    }
};

void option1() {
    string name, dob, address;
    int age;
    cout << "Enter Name: ";
    getline(cin, name);
    cout << "Enter Date of Birth (DD-MM-YYYY): ";
    getline(cin, dob);
    cout << "Enter Age: ";
    while(!(cin >> age)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Enter Age: "; }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Address: ";
    getline(cin, address);
    displayPlain(name, dob, age, address);
}

void option2() {
    struct Person {
        string name;
        string dob;
        int age;
        string address;
        void display() const {
            cout << "Name: " << name << '\n';
            cout << "Date of Birth: " << dob << '\n';
            cout << "Age: " << age << '\n';
            cout << "Address: " << address << '\n';
        }
    };
    Person p;
    cout << "Enter Name: ";
    getline(cin, p.name);
    cout << "Enter Date of Birth (DD-MM-YYYY): ";
    getline(cin, p.dob);
    cout << "Enter Age: ";
    while(!(cin >> p.age)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Enter Age: "; }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Address: ";
    getline(cin, p.address);
    p.display();
}

void option3() {
    class PersonCtor {
    public:
        string name;
        string dob;
        int age;
        string address;
        PersonCtor(const string &n, const string &d, int a, const string &addr)
            : name(n), dob(d), age(a), address(addr) {}
        void display() const { 
            cout << "Name: " << name << '\n';
            cout << "Date of Birth: " << dob << '\n';
            cout << "Age: " << age << '\n';
            cout << "Address: " << address << '\n';
        }
    };
    string name, dob, addr;
    int age;
    cout << "Enter Name: ";
    getline(cin, name);
    cout << "Enter Date of Birth (DD-MM-YYYY): ";
    getline(cin, dob);
    cout << "Enter Age: ";
    while(!(cin >> age)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Enter Age: "; }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Address: ";
    getline(cin, addr);
    PersonCtor p(name, dob, age, addr);
    p.display();
}

void option4() {
    class PersonOver {
    public:
        string name;
        string dob;
        int age;
        string address;
        PersonOver() : name(""), dob(""), age(0), address("") {}
        PersonOver(const string &n, const string &d, int a, const string &addr)
            : name(n), dob(d), age(a), address(addr) {}
        void display() const {
            cout << "Name: " << name << '\n';
            cout << "Date of Birth: " << dob << '\n';
            cout << "Age: " << age << '\n';
            cout << "Address: " << address << '\n';
        }
    };
    string name, dob, addr;
    int age;
    cout << "Enter Name: ";
    getline(cin, name);
    cout << "Enter Date of Birth (DD-MM-YYYY): ";
    getline(cin, dob);
    cout << "Enter Age: ";
    while(!(cin >> age)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Enter Age: "; }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Address: ";
    getline(cin, addr);
    PersonOver p(name, dob, age, addr);
    p.display();
}

void option5() {
    class PersonEncap {
    private:
        string name;
        string dob;
        int age;
        string address;
    public:
        void setName(const string &n) { name = n; }
        void setDob(const string &d) { dob = d; }
        void setAge(int a) { age = a; }
        void setAddress(const string &addr) { address = addr; }
        void display() const {
            cout << "Name: " << name << '\n';
            cout << "Date of Birth: " << dob << '\n';
            cout << "Age: " << age << '\n';
            cout << "Address: " << address << '\n';
        }
    };
    PersonEncap p;
    string name, dob, addr;
    int age;
    cout << "Enter Name: ";
    getline(cin, name);
    cout << "Enter Date of Birth (DD-MM-YYYY): ";
    getline(cin, dob);
    cout << "Enter Age: ";
    while(!(cin >> age)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Enter Age: "; }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Address: ";
    getline(cin, addr);
    p.setName(name);
    p.setDob(dob);
    p.setAge(age);
    p.setAddress(addr);
    p.display();
}

void option6() {
    class PersonFriend {
    public:
        string name;
        string dob;
        int age;
        string address;
        void setAndDisplay(const string &n, const string &d, int a, const string &addr){
            name = n;
            dob = d;
            age = a;
            address = addr;
            cout << "Name: " << name << '\n';
            cout << "Date of Birth: " << dob << '\n';
            cout << "Age: " << age << '\n';
            cout << "Address: " << address << '\n';
        }
    };
    string name, dob, addr;
    int age;
    cout << "Enter Name: ";
    getline(cin, name);
    cout << "Enter Date of Birth (DD-MM-YYYY): ";
    getline(cin, dob);
    cout << "Enter Age: ";
    while(!(cin >> age)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Enter Age: "; }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Address: ";
    getline(cin, addr);
    PersonFriend p;
    p.setAndDisplay(name, dob, age, addr);
}

void option7() {
    class PersonBase {
    protected:
        string name;
        string dob;
        int age;
        string address;
    public:
        void set(const string &n, const string &d, int a, const string &addr) { name = n; dob = d; age = a; address = addr; }
        void displayBase() const {
            cout << "Name: " << name << '\n';
            cout << "Date of Birth: " << dob << '\n';
            cout << "Age: " << age << '\n';
            cout << "Address: " << address << '\n';
        }
    };
    class PersonDerived : public PersonBase {
    public:
        void display() const { displayBase(); }
    };
    string name, dob, addr;
    int age;
    cout << "Enter Name: ";
    getline(cin, name);
    cout << "Enter Date of Birth (DD-MM-YYYY): ";
    getline(cin, dob);
    cout << "Enter Age: ";
    while(!(cin >> age)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Enter Age: "; }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Address: ";
    getline(cin, addr);
    PersonDerived p;
    p.set(name, dob, age, addr);
    p.display();
}

void option8() {
    class PersonBase {
    protected:
        string name;
        string dob;
        int age;
        string address;
    public:
        void setData(const string &n, const string &d, int a, const string &addr) { name = n; dob = d; age = a; address = addr; }
        void display() const {
            cout << "Name: " << name << '\n';
            cout << "Date of Birth: " << dob << '\n';
            cout << "Age: " << age << '\n';
            cout << "Address: " << address << '\n';
        }
    };
    class PersonDerived : public PersonBase {
    public:
        void display() const {
            cout << "Name: " << name << '\n';
            cout << "Date of Birth: " << dob << '\n';
            cout << "Age: " << age << '\n';
            cout << "Address: " << address << '\n';
        }
    };
    string name, dob, addr;
    int age;
    cout << "Enter Name: ";
    getline(cin, name);
    cout << "Enter Date of Birth (DD-MM-YYYY): ";
    getline(cin, dob);
    cout << "Enter Age: ";
    while(!(cin >> age)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Enter Age: "; }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Address: ";
    getline(cin, addr);
    PersonDerived d;
    d.setData(name, dob, age, addr);
    PersonBase* ptr = &d;
    ptr->display();
}

void option9() {
    class PersonBaseV {
    protected:
        string name;
        string dob;
        int age;
        string address;
    public:
        void setData(const string &n, const string &d, int a, const string &addr) { name = n; dob = d; age = a; address = addr; }
        virtual void display() const {
            cout << "Name: " << name << '\n';
            cout << "Date of Birth: " << dob << '\n';
            cout << "Age: " << age << '\n';
            cout << "Address: " << address << '\n';
        }
        virtual ~PersonBaseV() {}
    };
    class PersonDerivedV : public PersonBaseV {
    public:
        void display() const override {
            cout << "Name: " << name << '\n';
            cout << "Date of Birth: " << dob << '\n';
            cout << "Age: " << age << '\n';
            cout << "Address: " << address << '\n';
        }
    };
    string name, dob, addr;
    int age;
    cout << "Enter Name: ";
    getline(cin, name);
    cout << "Enter Date of Birth (DD-MM-YYYY): ";
    getline(cin, dob);
    cout << "Enter Age: ";
    while(!(cin >> age)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Enter Age: "; }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Address: ";
    getline(cin, addr);
    PersonDerivedV *d = new PersonDerivedV();
    d->setData(name, dob, age, addr);
    PersonBaseV* basePtr = d;
    basePtr->display();
    delete d;
}

void option10() {
    string name, dob, addr;
    int age;
    cout << "Enter Name: ";
    getline(cin, name);
    cout << "Enter Date of Birth (DD-MM-YYYY): ";
    getline(cin, dob);
    cout << "Enter Age: ";
    while(!(cin >> age)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Enter Age: "; }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Address: ";
    getline(cin, addr);
    PersonTemplate<string, string, int, string> p(name, dob, age, addr);
    p.display();
}

void option11() {
    string name, dob, addr;
    int age;
    cout << "Enter Name: ";
    getline(cin, name);
    cout << "Enter Date of Birth (DD-MM-YYYY): ";
    getline(cin, dob);
    cout << "Enter Age: ";
    while(!(cin >> age)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Enter Age: "; }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Address: ";
    getline(cin, addr);
    displayPlain(name, dob, age, addr);
}

int main() {
    while(true) {
        cout << "\nSelect option (1-11) to display info using different C++ concepts\n";
        cout << "1. Object/Attribute and Behaviour Identification\n";
        cout << "2. Class and Object\n";
        cout << "3. Class, Object and Constructor\n";
        cout << "4. Class, Object and Constructor Overloading\n";
        cout << "5. Encapsulation (Access Specifiers)\n";
        cout << "6. Friend Function\n";
        cout << "7. Inheritance\n";
        cout << "8. Polymorphism (without virtual)\n";
        cout << "9. Polymorphism (with virtual)\n";
        cout << "10. Templates\n";
        cout << "11. Simple display (direct)\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        int choice;
        if(!(cin >> choice)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Invalid input\n"; continue; }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if(choice == 0) break;
        switch(choice) {
            case 1: option1(); break;
            case 2: option2(); break;
            case 3: option3(); break;
            case 4: option4(); break;
            case 5: option5(); break;
            case 6: option6(); break;
            case 7: option7(); break;
            case 8: option8(); break;
            case 9: option9(); break;
            case 10: option10(); break;
            case 11: option11(); break;
            default: cout << "Invalid choice\n"; break;
        }
    }
    return 0;
}
