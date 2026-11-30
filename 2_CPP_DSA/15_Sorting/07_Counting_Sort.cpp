#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    void countingSort(vector<int>& arr) {
        if (arr.empty()) return;
        
        int n = arr.size();
        
        int max_val = *max_element(arr.begin(), arr.end());
        
        vector<int> count(max_val + 1, 0);
        for (int i = 0; i < n; i++) {
            count[arr[i]]++;
        }
        
        for (int i = 1; i <= max_val; i++) {
            count[i] += count[i - 1];
        }
        
        vector<int> output(n);
        for (int i = n - 1; i >= 0; i--) {
            int val = arr[i];
            output[count[val] - 1] = val;
            count[val]--;            
        }
        
        for (int i = 0; i < n; i++) {
            arr[i] = output[i];
        }
    }
};

int main() {
    vector<int> arr = {4, 2, 2, 8, 3, 3, 1};
    
    Solution sol;
    sol.countingSort(arr);
    
    cout << "Counting Sorted Array: ";
    for (int num : arr) cout << num << " ";
    cout << endl;
    // Output: 1 2 2 3 3 4 8
    
    return 0;
}























/*
 * Problem: Counting Sort (Sorting Algorithm)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কাউন্টিং সর্ট কোনো তুলনা-ভিত্তিক (comparison-based) সর্টিং নয়। 
 * এটি প্রতিটি উপাদানের ফ্রিকোয়েন্সি (count) গুনে তাদেরকে সর্ট করে। 
 * এটি তখনই বেশি কার্যকর যখন অ্যারের মানগুলোর রেঞ্জ (Range) অ্যারের সাইজের কাছাকাছি হয়।
 * 
 * Optimal Approach:
 * ১. অ্যারের সর্বোচ্চ মান (max_val) বের করব।
 * ২. `max_val + 1` সাইজের একটি `count` অ্যারে বানাব (0 দিয়ে ইনিশিয়ালাইজ করা)।
 * ৩. মূল অ্যারের প্রতিটি উপাদানের ফ্রিকোয়েন্সি `count` অ্যারেতে সেভ করব।
 * ৪. `count` অ্যারেটিকে Prefix Sum অ্যারেতে রূপান্তর করব। 
 *    (এতে করে আমরা জানতে পারব কোন উপাদানটি সর্টেড অ্যারের কোন ইনডেক্সে বসবে)।
 * ৫. মূল অ্যারেটি পেছন থেকে ট্রাভার্স করব (stability বজায় রাখার জন্য), 
 *    উপাদানটিকে তার সঠিক পজিশনে (`count[val] - 1`) বসাব এবং `count[val]` ১ কমিয়ে দেব।
 * 
 * Time Complexity: O(N + K) - যেখানে K হলো সর্বোচ্চ মান (Range)।
 * Space Complexity: O(N + K) - আউটপুট এবং কাউন্ট অ্যারের জন্য।
 */