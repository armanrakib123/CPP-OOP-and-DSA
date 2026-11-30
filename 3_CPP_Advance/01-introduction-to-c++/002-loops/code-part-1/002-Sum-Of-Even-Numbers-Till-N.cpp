#include<iostream>

using namespace std;

int main(){
    int N;
    cin >> N;
    
    int sum = 0 , ptr = 2;
    while( ptr <= N ){
        sum += ptr;
        ptr = ptr+2;
    }
    cout << sum << endl;
}