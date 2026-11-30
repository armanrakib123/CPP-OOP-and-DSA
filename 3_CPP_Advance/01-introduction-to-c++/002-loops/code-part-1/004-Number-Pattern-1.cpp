#include<iostream>
using namespace std;

int main(){
	int N;
    cin >> N;

    int i=1;
    while(i <= N){
        int j = i, k =1;
        while(k <= i){
            cout << j;
            j = j+1;
            k = k+1;
        }
        cout << endl;
        i = i+1;
    }  
  
}