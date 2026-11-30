# include <iostream>
using namespace std;


//AND


int main(){
    int num_1, num_2;
    cout << "please enter num1 and num 2: ";
    cin >> num_1 >> num_2;
    if (num_1 > 1 && num_2 == 5){
        cout << "ok" << endl;
    }
    return 0;
}


//OR


int main(){
    int num1, num2;
    cin >> num1 >> num2;
    if (num1 > 1 || num2 == 5){
        cout << "ok" << endl;
    }
    return 0;
}


//NOT


int main(){
    int num1, num2;
    cin >> num1 >> num2;
    if (!(num1 == num2)){
        cout << "Not Equal" << endl;
    }
    return 0;
}
