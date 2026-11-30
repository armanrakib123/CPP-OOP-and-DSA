#include<iostream>
using namespace std;

int main(){

    int marks[6] = {45, 46 , 47, 48, 49, 50};

    int* p = marks;
    cout<<"*p++ : "<<*p++<<endl;
    cout<<"*p++ : "<<*p++<<endl;
    cout<<"*(++p) : "<<*(++p)<<endl;

    return 0;
}