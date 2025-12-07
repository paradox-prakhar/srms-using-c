#include <bits/stdc++.h>
using namespace std;


    void innerFunction(){
        try{
            throw runtime_error("file is corrupted");

        }
        catch(const runtime_error &e){
            cout<<"inner logging error is found";
            throw;

        }

    }
int main(){
    try{
        innerFunction();

    }
    catch(const runtime_error &e){
        cout<<"Outer : "<<e.what()<<endl;
    }
    return 0;
}