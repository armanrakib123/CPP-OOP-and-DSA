#include<iostream>
using namespace std;

int main() {
    int x, n;
    cin >> x >> n ;

    int i=0, result = 1;
    while( i < n){
        result *= x;
        i = i+1;
    }
    cout << result << endl;

    return 0;
}