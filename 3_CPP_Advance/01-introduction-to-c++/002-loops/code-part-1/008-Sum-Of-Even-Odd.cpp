#include<iostream>
using namespace std;

int main() {
    int N;
    cin >> N;

    long int sumEven = 0 , sumOdd = 0; 
    while(N){
        int digit = N % 10;
        if(digit % 2 == 0){
            sumEven += digit;
        } else{
            sumOdd += digit;
        }
        N = N / 10;
    }
    cout << sumEven << " " << sumOdd;

    return 0;
}