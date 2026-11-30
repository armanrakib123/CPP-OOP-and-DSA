#include<iostream>
using namespace std;

typedef struct employee
{
    int eid;  
    char favChar;   
    float salary;   
} ep; 

int main(){

    ep harry;
    ep geeta;
    ep shubham;

    harry.eid = 1;
    harry.favChar = 'c';
    harry.salary = 12000000;

    cout<<"The value is "<<harry.eid<<endl;
    cout<<"The value is "<<harry.favChar<<endl;
    cout<<"The value is "<<harry.salary<<endl;

    return 0;
}