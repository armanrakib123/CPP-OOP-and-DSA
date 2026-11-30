#include<iostream>
using namespace std;

float si(int principal, int time, float rate=5.9){
    return (principal*time*rate)/100;
}

int main(){
    int p, t;
    float r;
    cout<<"Principal Amout : ";
    cin>>p;
    cout<<"Time : ";
    cin>>t;
    cout<<"Rate of Interest : ";
    cin>>r;
    cout<<"Simple Interest is : "<<si(p,t)<<endl;
    cout<<"Simple Interest is : "<<si(p,t,r)<<endl;

    return 0;
}