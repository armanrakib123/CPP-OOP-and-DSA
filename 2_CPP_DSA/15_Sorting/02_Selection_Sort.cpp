#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
    void selectionSort(vector<int>& arr) {
        int n = arr.size();
        
        for (int i = 0; i < n - 1; i++) {
            int min_index = i; 
            
            for (int j = i + 1; j < n; j++) {
                if (arr[j] < arr[min_index]) {
                    min_index = j;
                }
            }
            
            if (min_index != i) {
                swap(arr[i], arr[min_index]);
            }
        }
    }
};

int main() {
    vector<int> arr = {64, 25, 12, 22, 11};
    
    Solution sol;
    sol.selectionSort(arr);
    
    cout << "Selection Sorted Array: ";
    for (int num : arr) cout << num << " ";
    cout << endl;
    // Output: 11 12 22 25 64
    
    return 0;
}

















/*
 * Problem: Selection Sort (Sorting Algorithm)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * সিলেকশন সর্ট হলো এমন একটি অ্যালগরিদম যা আনসর্টেড অংশ থেকে বারবার সবচেয়ে ছোট (minimum) উপাদানটি "সিলেক্ট" করে 
 * এবং তাকে সর্টেড অংশের একেবারে শুরুতে এনে বসিয়ে দেয়।
 * 
 * Optimal Approach:
 * ১. আমরা পুরো অ্যারেতে লুপ চালাব। বর্তমান ইনডেক্স `i` কে ধরে নেব `min_index`।
 * ২. এরপর `i + 1` থেকে শেষ পর্যন্ত লুপ চালিয়ে সবচেয়ে ছোট উপাদানটি খুঁজব এবং তার ইনডেক্সটি `min_index` এ সেভ করব।
 * ৩. ভেতরের লুপ শেষে `arr[i]` এবং `arr[min_index]` সোয়াপ (swap) করে দেব।
 * ৪. এভাবে প্রতিবার একটি করে ছোট উপাদান তার সঠিক জায়গায় চলে আসবে।
 * 
 * Time Complexity: O(N^2) (সব কেসের জন্যই, কারণ এটি সবসময় ছোট উপাদান খুঁজবেই)
 * Space Complexity: O(1)
 */