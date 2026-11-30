#include <iostream>
using namespace std;

int main(){
    int first_number;
    int second_number;
    cout << "please enter your first number: " << endl;
    cin >> first_number;
    cout << "please enter your second number: " << endl;
    cin >> second_number;

    if (first_number > second_number){
        for (int i = 0; first_number>=second_number; i++){
            cout << first_number << " ";
            first_number --;
        }
    }
    else{
        for (int i = 0; second_number>=first_number; i++){
            cout << second_number << " ";
            second_number --;
        }
    }
    return 0;
}