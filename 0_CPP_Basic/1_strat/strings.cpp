#include<iostream>
#include<string> 
using namespace std;

int main(){
    string name;
    cout<<"enter your name : ";
    cin>>name;
    cout<<"Welcome "<<name<<endl;
    cout<<"Your name contains "<<name.length()<<" characters"<<endl;
    cout<<"5th character is  "<<name.at(5)<<" characters"<<endl; 
    return 0;
}