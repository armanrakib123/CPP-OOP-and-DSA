#include <iostream>
using namespace std;

int main(){
    int number_of_star;
    int sum = 0;
    cout << "Please Enter Number of Star: ";
    cin >> number_of_star;
    for (int i=0; i<number_of_star; i++){
        for (int j=0; j<=i; j++ ){
            cout<<"*";
        }
        cout<<""<<endl;
    }
    return 0;
}
