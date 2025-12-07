#include <bits/stdc++.h>
using namespace std;
template<typename T>
class Pair{
    public:
    T value1 ,value2;
    void set(T v1 , T v2){
        value1=v1;
        value2=v2;
    }
    void print(){
        cout<<"V1 :"<<value1<<endl<<" V2 :"<<value2<<endl;
    }
};
int main(){
    Pair<int>p;
    p.set(23,45);
    p.print();
    Pair<string> s;
    s.set("Prakhar", "Raj");
    s.print();


    return 0;
}   