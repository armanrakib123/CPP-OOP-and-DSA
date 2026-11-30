#include<iostream>
#include<cmath>
using namespace std;

int main() {
    int basicSalary;
    char ch;
    cin >> basicSalary >> ch;

    double hra = 0.2 * basicSalary;
    double da = 0.5 * basicSalary;
    double pf = 0.11 * basicSalary;

    int allow;
    if(ch == 'A'){
        allow = 1700;
    } else if (ch == 'B'){
        allow = 1500;
    } else {
        allow = 1300;
    }

    double totalSalary = basicSalary + hra + da + allow - pf;
    int total = round(totalSalary);

    cout << total << endl;

    return 0;
}