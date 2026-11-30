#include<iostream>
using namespace std;

int main(){

    int a=3;
    int* b = &a;

    cout<<"The address of a is : "<<&a<<endl;
    cout<<"The address of a is : "<<b<<endl;

    cout<<"The value of address at b is : "<<*b<<endl;  

    int** c = &b;
    cout<<"The Address of b is : "<<&b<<endl;    
    cout<<"The Address of b is : "<<c<<endl;    
    cout<<"The value at Address c is : "<<*c<<endl;    
    cout<<"The value at Address value_at(value_at(c) is : "<<**c<<endl;    

    return 0;
}