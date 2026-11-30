#include<iostream>
using namespace std;

int main(){
    int marks[6] = {45, 46 , 47, 48, 49, 50};
    int mathmarks[4];

    mathmarks[0] = 12;
    mathmarks[1] = 13;
    mathmarks[2] = 14;
    mathmarks[3] = 15;    
    
    cout<<"Via For loop : "<<endl<<endl;
    for(int i=0; i<6; i++)
    {
        cout<<marks[i]<<endl;
    }
    cout<<endl;

    int i=0;
    
    cout<<"Via while loop : "<<endl<<endl;
    while(i<6)
    {
        cout<<marks[i]<<endl;
        i++;
    }
    cout<<endl;

    cout<<"Via do while loop : "<<endl<<endl;
    int j=0;
    do{
        cout<<marks[j]<<endl;
        j++;
    }while(i<6);

    cout<<endl;
    return 0;
}