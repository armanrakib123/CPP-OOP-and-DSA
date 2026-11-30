#include<iostream>
using namespace std;

union money {

    int rice;
    char carname; 
    float pound; 
}; 

int main(){

    union money m1;
    m1.rice = 34;
    m1.carname = 'b';
    m1.pound = 33.9;

    cout<<"The value is "<<m1.pound<<endl;   
    return 0;
}