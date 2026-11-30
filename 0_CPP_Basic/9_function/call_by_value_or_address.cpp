#include<iostream>
using namespace std;

int sum(int a, int b){
    int c = a+b;
    return c;
}


void swap(int a, int b){
    int temp = a;
    a = b;
    b = temp;
}


void swappointer(int* a, int* b){
    int temp = *a;
    *a = *b;
    *b = temp;
}

void referencevar(int &a, int &b){
    int temp = a;
    a = b;
    b = temp;
}

int main(){   
    int a=4, b=5;
    cout<<"The value of a : "<<a<<" and the value of b : "<<b<<endl;
    swap(a,b);   
    cout<<"The value of a : "<<a<<" and the value of b : "<<b<<endl;

    referencevar(a, b);
    cout<<"The value of a : "<<a<<" and the value of b : "<<b<<endl;

    return 0;
}
