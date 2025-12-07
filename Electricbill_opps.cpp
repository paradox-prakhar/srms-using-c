#include <iostream>
using namespace std;

long long compute(long long u) {
    if (u < 100) return u * 50LL;
    else if (u <= 150) return u * 75LL;
    else return u * 100LL;
}

template<typename T>
class HomeT {
public:
    int id; T units; long double bill;
    void input() { cout << "Enter Home ID: "; cin >> id; cout << "Enter Units: "; cin >> units; }
    void calc() { bill = (long double)compute((long long)units); }
    void display() const { cout << "Home " << id << " | Units: " << units << " | Bill: " << bill << endl; }
    long double getBill() const { return bill; }
};

void option_class_object() {
    struct Home { int id; long long units; long long bill; } homes[10];
    long long total = 0;
    for (int i = 0; i < 10; ++i) {
        cout << "Enter Home ID: "; cin >> homes[i].id;
        cout << "Enter Units: "; cin >> homes[i].units;
        homes[i].bill = compute(homes[i].units);
        total += homes[i].bill;
    }
    for (int i = 0; i < 10; ++i) cout << "Home " << homes[i].id << " | Units: " << homes[i].units << " | Bill: " << homes[i].bill << endl;
    cout << "Total Community Bill = " << total << endl;
}

void option_constructor() {
    class Home {
    public:
        int id; long long units; long long bill;
        Home() { cout << "Enter Home ID: "; cin >> id; cout << "Enter Units: "; cin >> units; bill = compute(units); }
        void display() { cout << "Home " << id << " | Units: " << units << " | Bill: " << bill << endl; }
    };
    Home homes[10];
    long long total = 0;
    for (int i = 0; i < 10; ++i) { homes[i].display(); total += homes[i].bill; }
    cout << "Total Community Bill = " << total << endl;
}

void option_ctor_overload() {
    class Home {
    public:
        int id; long long units; long long bill;
        Home() { cout << "Enter Home ID: "; cin >> id; cout << "Enter Units: "; cin >> units; bill = compute(units); }
        Home(int _id, long long _units) : id(_id), units(_units), bill(compute(_units)) {}
        void display() { cout << "Home " << id << " | Units: " << units << " | Bill: " << bill << endl; }
    };
    Home homes[10];
    Home sample(999, 123);
    long long total = sample.bill;
    sample.display();
    for (int i = 1; i < 10; ++i) { homes[i].display(); total += homes[i].bill; }
    cout << "Total Community Bill = " << total << endl;
}

void option_encapsulation() {
    class Home {
    private:
        int id; long long units; long long bill;
        void calc() { bill = compute(units); }
    public:
        void input() { cout << "Enter Home ID: "; cin >> id; cout << "Enter Units: "; cin >> units; calc(); }
        void display() const { cout << "Home " << id << " | Units: " << units << " | Bill: " << bill << endl; }
        long long getBill() const { return bill; }
    };
    Home homes[10];
    long long total = 0;
    for (int i = 0; i < 10; ++i) homes[i].input();
    for (int i = 0; i < 10; ++i) { homes[i].display(); total += homes[i].getBill(); }
    cout << "Total Community Bill = " << total << endl;
}

void option_friend_function() {
    class Home {
    private:
        int id; long long units; long long bill;
        void calc() { bill = compute(units); }
    public:
        void input() { cout << "Enter Home ID: "; cin >> id; cout << "Enter Units: "; cin >> units; calc(); }
        void display() const { cout << "Home " << id << " | Units: " << units << " | Bill: " << bill << endl; }
        long long getBill() const { return bill; }
    };
    Home homes[10];
    long long total = 0;
    for (int i = 0; i < 10; ++i) homes[i].input();
    for (int i = 0; i < 10; ++i) { homes[i].display(); total += homes[i].getBill(); }
    cout << "Total Community Bill = " << total << endl;
}

void option_inheritance() {
    class HomeBase {
    protected:
        int id; long long units;
    public:
        void input() { cout << "Enter Home ID: "; cin >> id; cout << "Enter Units: "; cin >> units; }
        int getId() const { return id; }
        long long getUnits() const { return units; }
    };
    class BilledHome : public HomeBase {
    private:
        long long bill;
    public:
        void calc() { bill = compute(getUnits()); }
        void display() const { cout << "Home " << getId() << " | Units: " << getUnits() << " | Bill: " << bill << endl; }
        long long getBill() const { return bill; }
    };
    BilledHome homes[10];
    long long total = 0;
    for (int i = 0; i < 10; ++i) { homes[i].input(); homes[i].calc(); }
    for (int i = 0; i < 10; ++i) { homes[i].display(); total += homes[i].getBill(); }
    cout << "Total Community Bill = " << total << endl;
}

void option_poly_no_virtual() {
    class Base {
    public:
        long long calcAndReturn(long long units) { return compute(units); }
        void show(int id, long long units) { cout << "[Base] Home " << id << " | Units: " << units << " | Bill: " << calcAndReturn(units) << endl; }
    };
    class Derived : public Base {
    public:
        long long calcAndReturn(long long units, int dummy) { return compute(units); }
        void show(int id, long long units) { cout << "[Derived] Home " << id << " | Units: " << units << " | Bill: " << calcAndReturn(units,0) << endl; }
    };
    Derived objs[10];
    Base* p;
    long long total = 0;
    for (int i = 0; i < 10; ++i) {
        int id; long long units; cout << "Enter Home ID: "; cin >> id; cout << "Enter Units: "; cin >> units;
        objs[i].show(id, units);
        total += compute(units);
        p = &objs[i];
        p->show(id, units);
    }
    cout << "Total Community Bill = " << total << endl;
}

void option_poly_virtual() {
    class Base {
    public:
        virtual long long calculate(int id, long long units) { long long b = compute(units); cout << "[Base] Home " << id << " | Units: " << units << " | Bill: " << b << endl; return b; }
        virtual ~Base() = default;
    };
    class Derived : public Base {
    public:
        long long calculate(int id, long long units) override { long long b = compute(units); cout << "[Derived] Home " << id << " | Units: " << units << " | Bill: " << b << endl; return b; }
    };
    Derived objs[10];
    long long total = 0;
    for (int i = 0; i < 10; ++i) {
        int id; long long units; cout << "Enter Home ID: "; cin >> id; cout << "Enter Units: "; cin >> units;
        Base* p = &objs[i];
        total += p->calculate(id, units);
    }
    cout << "Total Community Bill = " << total << endl;
}

void option_template() {
    HomeT<long long> homes[10];
    long double total = 0;
    for (int i = 0; i < 10; ++i) { homes[i].input(); homes[i].calc(); }
    for (int i = 0; i < 10; ++i) { homes[i].display(); total += homes[i].getBill(); }
    cout << "Total Community Bill = " << total << endl;
}

int main() {
    cout << "1.Class & Object\n2.Constructor\n3.Constructor Overload\n4.Encapsulation\n5.Friend Function\n6.Inheritance\n7.Polymorphism (no virtual)\n8.Polymorphism (virtual)\n9.Template\n10.Exit\nChoose: ";
    int ch; cin >> ch;
    switch (ch) {
        case 1: option_class_object(); break;
        case 2: option_constructor(); break;
        case 3: option_ctor_overload(); break;
        case 4: option_encapsulation(); break;
        case 5: option_friend_function(); break;
        case 6: option_inheritance(); break;
        case 7: option_poly_no_virtual(); break;
        case 8: option_poly_virtual(); break;
        case 9: option_template(); break;
        default: break;
    }
    return 0;
}
