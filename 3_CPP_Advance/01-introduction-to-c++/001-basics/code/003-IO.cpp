#include <iostream>
using namespace std;

void problem1(){
    int a, b; 
    cin >> a;
    cin >> b;
    cout << (a+b) << endl;                         
    cout<<"========================"<<endl;

    double d;
    char c;
    cin >> d >> c;
    cout << a << d << c << endl;
    cout<<"========================"<<endl;
}

void countAndPrintNumberOfChars(){
    char ch;
    ch = cin.get();

    int sumOfChars = 0, sumOfDigits = 0, sumOfSpaces=0;
    while(ch != '$'){
        if(ch >= 97 && ch <= 122){
            sumOfChars++;
        } else if(ch >= 48 && ch <= 57){
            sumOfDigits++;
        } else if(ch == '\n' || ch == ' ' || ch =='\t'){
            sumOfSpaces++;
        }
        ch = cin.get();
    }
    cout << sumOfChars << " " << sumOfDigits << " " << sumOfSpaces ;
}
void assignment1(){
    countAndPrintNumberOfChars();
}

int main() {
    problem1();
    assignment1();
}