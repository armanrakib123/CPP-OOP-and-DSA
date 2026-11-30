#include <iostream>
#include <vector>

using namespace std;


class Solution {
public:
    void insertionSort(vector<int>& arr) {
        int n = arr.size();
        
        for (int i = 1; i < n; i++) {
            int key = arr[i];
            int j = i - 1;
            
            while (j >= 0 && arr[j] > key) {
                arr[j + 1] = arr[j];
                j--;
            }
            
            arr[j + 1] = key;
        }
    }
};

int main() {
    vector<int> arr = {12, 11, 13, 5, 6};
    
    Solution sol;
    sol.insertionSort(arr);
    
    cout << "Insertion Sorted Array: ";
    for (int num : arr) cout << num << " ";
    cout << endl;
    // Output: 5 6 11 12 13
    
    return 0;
}
























/*
 * Problem: Insertion Sort (Sorting Algorithm)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * ইনসার্শন সর্ট ঠিক সেভাবে কাজ করে যেভাবে আমরা তাস খেলি (Playing Cards)। 
 * আমরা একে একে একটি তাস তুলি এবং আমাদের হাতের সর্টেড তাসের মধ্যে তার সঠিক জায়গায় তাকে "ইনসার্ট" (insert) করি।
 * 
 * Optimal Approach:
 * ১. প্রথম উপাদানটি সর্টেড ধরে নিয়ে লুপ শুরু করব 1 থেকে (index `1` to `n-1`)।
 * ২. বর্তমান উপাদানটিকে একটি `key` ভ্যারিয়েবলে রাখব।
 * ৩. এরপর `key` এর আগের সবগুলো উপাদানের সাথে তুলনা করব। 
 * ৪. যদি আগের উপাদানটি `key` এর চেয়ে বড় হয়, তবে তাকে এক ঘর ডানদিকে সরিয়ে (shift) দেব।
 * ৫. যখন এমন একটি উপাদান পাব যা `key` এর চেয়ে ছোট, তখন সেই খালি জায়গায় `key` বসিয়ে দেব।
 * 
 * Time Complexity: 
 *   - Worst & Average Case: O(N^2)
 *   - Best Case (Already Sorted): O(N)
 * Space Complexity: O(1)
 */