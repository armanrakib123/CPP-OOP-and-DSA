#include<iostream>
using namespace std;

int main(){
    
    int i=0;
    do{
        cout<<i<<endl;
        i++;
    }while(i<=10);

    do{
        cout<<"\nin do while loop the loop is running once even if the condition is false"<<endl;
        cout<<"i"+ i<<endl;
        i++;
    }while(false);
    
    return 0;
}