#include<iostream>
using namespace std;

int main(){
    bool a = true;
    cout << a<<endl;                                                 //Output: 1
    cout<<"========================"<<endl;

    cout << ('a' + 1)<<endl;                                         //Output: b
    cout<<"========================"<<endl;

    int i = 'c';
    cout << i << endl;                                                //Output: 99
    cout<<"========================"<<endl;

    char c = 74;
    cout << c <<endl;                                                 //Output: J
    cout<<"========================"<<endl;

    int a1 = 10;
    char ch = 'a';
    ch = ch + a1;
    cout << ch << endl;                                                //Output: k
    cout<<"========================"<<endl;

    return 0;
}