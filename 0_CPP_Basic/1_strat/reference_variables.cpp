#include<iostream>
using namespace std;

int c =45;

int main(){

    float d=34.4f;  
    long double e=34.4l; 
    cout<<"The value of d : "<<d<<endl<<"The value of e : "<<e<<endl;

    float p = 455;
    float & y = p; 
    cout<<p<<endl;
    cout<<y<<endl;
    
    return 0;
}