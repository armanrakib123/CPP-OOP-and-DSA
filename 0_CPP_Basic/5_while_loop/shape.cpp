#include <iostream>
using namespace std;

int main(){
    int number_of_star;
    int sum = 0;
    cout << "please enter number of star: ";
    cin >> number_of_star;
    while (number_of_star > 0){
        cout << "*" << endl;
        number_of_star --;
    }
    return 0;
}
