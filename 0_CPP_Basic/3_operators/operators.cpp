#include<iostream>
using namespace std;

int main(){
    int a=4, b=6;
    cout<<"Operators in c++"<<endl;
    
    cout<<"Following are the types of Operators in c++"<<endl; 

    cout<<"the value of a+b : "<<a+b<<endl; 
    cout<<"the value of a-b : "<<a-b<<endl;  
    cout<<"the value of a*b : "<<a*b<<endl;  
    cout<<"the value of a/b : "<<a/b<<endl; 
    cout<<"the value of a%b : "<<a%b<<endl;  
    cout<<endl;

    
    cout<<"the value of a++ : "<<a++<<endl; 
    cout<<"the value of a-- : "<<a--<<endl; 
    
    cout<<"the value of ++a : "<<++a<<endl; 
    cout<<"the value of --b : "<<--a<<endl;
    cout<<endl;

    cout<<"The Comparison operators are as following :"<<endl;
    cout<<"the value a==b is "<<(a==b)<<endl;    
    cout<<"the value a>=b is "<<(a>=b)<<endl;      
    cout<<"the value a<=b is "<<(a<=b)<<endl;          
    cout<<"the value a>b is "<<(a>b)<<endl;  
    cout<<"the value a<b is "<<(a<b)<<endl;    
    cout<<"the value a!=b is "<<(a!=b)<<endl;      
    cout<<endl;

    cout<<"The Logical operators are as following :"<<endl;
    cout<<"The value of logical and operator ((a>b) && (a==b)) : "<<((a>b) && (a==b))<<endl;
    cout<<"The value of logical or operator ((a<b) || (a==b)) : "<<((a<b) || (a==b))<<endl;
    cout<<"The value of logical not opoerator (!(a>b)) : "<<(!(a>b))<<endl;

    return 1;
}