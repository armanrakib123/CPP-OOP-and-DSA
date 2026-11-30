#include <iostream>
using namespace std;   

void problem1(){
    int x, y = 1;
    x = 10;
    if (x != 10 && x / 1 == 0)
        cout << y;
    else
        cout << ++y;
    cout <<endl;
}

void problem2(){
    int x = 15;
    int y = x++;
    int z = ++x;
    cout << y << " " << z << endl;
}

void problem3(){
    int x = 10;
    int y = 20;
    if(x++ > 10 && ++y > 20 ){
    cout << "Inside if ";
    } else{
    cout << "Inside else ";
    }
    cout << x << " " << y << endl;
}

void problem4(){
    int x = 10;
    int y = 20;
    if(x++ > 10 || ++y > 20 ){
    cout << "Inside if ";
    } else{
    cout << "Inside else ";
    }
    cout << x << " " << y << endl;
}

int main()
{
    double a = 6 / 4;
    int b  = 6 / 4;
    double c = a + b;
    cout << c << endl; 
    cout<<"========================"<<endl;

    double a1 = 55.5;
    cout<<"========================"<<endl;

    int var1 = 5;
    int var2 = 6;
    cout << (var1 > var2) << endl; 
    cout<<"========================"<<endl;

    problem1(); 
    cout<<"========================"<<endl;

    problem2();  
    cout<<"========================"<<endl;

    int g = 3;
    cout << (++g * 8) << endl; 
    cout<<"========================"<<endl;

    problem3();
    cout<<"========================"<<endl;

    problem4(); 
    cout<<"========================"<<endl;
}