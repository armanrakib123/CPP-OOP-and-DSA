#include<iostream>
using namespace std;

int factorial(int x){
    if(x<=1){
        return 1;
    }
    return x * factorial(x-1);
}


int fibseries(int x){
    if(x<2){
        return 1;
    }
    return fibseries(x-1) + fibseries(x-2);
}

int main(){

    int a;
    cout<<"Enter a number : ";
    cin>>a;
    cout<<"The value is "<<a<<"! is : "<<factorial(a)<<endl;
    cout<<"The "<<a<<"th term of Fibonacci Series is : "<<fibseries(a)<<endl;

    return 0;
}