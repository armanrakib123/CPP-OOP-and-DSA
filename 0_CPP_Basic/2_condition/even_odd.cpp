#include <iostream>
using namespace std;


int main(){
    int x, input_number;
    cout << "Please enter number (x): ";
    cin >> x;
    input_number = x;

    if(x % 2 == 0){
        cout << "even" << endl;
        x = x - 1;
        cout << "x: " << x << endl;
    }
    cout << input_number << endl;
    cout << "x: " << x << endl;
}