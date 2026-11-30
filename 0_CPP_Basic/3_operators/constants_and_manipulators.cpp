#include<iostream>
#include<iomanip> 
using namespace std;

int main(){
    
    int a=5, b=10, c=1234;
    cout<<"\nThe value of a without setw : "<<a<<endl;
    cout<<"The value of b without setw : "<<b<<endl;
    cout<<"The value of c without setw : "<<c<<endl;

    cout<<"The value of a without setw : "<<setw(4)<<a<<endl;
    cout<<"The value of b without setw : "<<setw(4)<<b<<endl;
    cout<<"The value of c without setw : "<<setw(4)<<c<<endl;

    return 0;
}