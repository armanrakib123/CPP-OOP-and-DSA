#include<iostream>
using namespace std;

int main() {
    int N;
    cin >> N;

    int i=1;
    while(i <= N){
        int l = 1;
        while(l <= N-i){
            cout << " ";
            l = l+1;
        }
        int j=i, k=1;
        while(k <= i){
            cout << j;
            j = j+1;
            k = k+1;
        }
        cout << endl;
        i = i+1;
    }   

    return 0;
}