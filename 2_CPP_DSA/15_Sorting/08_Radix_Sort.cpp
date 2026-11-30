#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class Solution {
private:
    void countSortByDigit(vector<int>& arr, int n, int exp) {
        vector<int> output(n);
        vector<int> count(10, 0); 
        
        for (int i = 0; i < n; i++) {
            int digit = (arr[i] / exp) % 10;
            count[digit]++;
        }
        
        for (int i = 1; i < 10; i++) {
            count[i] += count[i - 1];
        }
        
        for (int i = n - 1; i >= 0; i--) {
            int digit = (arr[i] / exp) % 10;
            output[count[digit] - 1] = arr[i];
            count[digit]--;
        }
        
        for (int i = 0; i < n; i++) {
            arr[i] = output[i];
        }
    }

public:
    void radixSort(vector<int>& arr) {
        if (arr.empty()) return;
        
        int max_val = *max_element(arr.begin(), arr.end());
        int n = arr.size();
        
        for (int exp = 1; max_val / exp > 0; exp *= 10) {
            countSortByDigit(arr, n, exp);
        }
    }
};

int main() {
    vector<int> arr = {170, 45, 75, 90, 802, 24, 2, 66};
    
    Solution sol;
    sol.radixSort(arr);
    
    cout << "Radix Sorted Array: ";
    for (int num : arr) cout << num << " ";
    cout << endl;
    // Output: 2 24 45 66 75 90 170 802
    
    return 0;
}






















/*
 * Problem: Radix Sort (Sorting Algorithm)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * রেডিক্স সর্ট হলো ডিজিট-বাই-ডিজিট (digit-by-digit) সর্টিং। 
 * এটি সংখ্যার এককের ঘর (1s), এরপর দশকের ঘর (10s), এরপর শতকের ঘর (100s) - এভাবে সর্ট করতে থাকে।
 * ডিজিট সর্ট করার জন্য এটি সাধারণত কাউন্টিং সর্ট ব্যবহার করে (যা stable হতে হবে)।
 * 
 * Optimal Approach:
 * ১. অ্যারের সর্বোচ্চ সংখ্যাটি বের করব, যাতে আমরা বুঝতে পারি কতগুলো ডিজিট আছে।
 * ২. একটি পজিশন ভ্যারিয়েবল `exp = 1` নেব (১ এর ঘরের জন্য)। 
 * ৩. যতক্ষণ `max_val / exp > 0` হবে, ততক্ষণ একটি কাস্টমাইজড কাউন্টিং সর্ট চালাব।
 * ৪. কাউন্টিং সর্টটি শুধুমাত্র বর্তমান ডিজিটের (`(arr[i] / exp) % 10`) ওপর ভিত্তি করে কাজ করবে।
 * 
 * Time Complexity: O(d * (N + b)) - যেখানে d হলো ডিজিট সংখ্যা এবং b হলো বেস (10)। মূলত O(N)।
 * Space Complexity: O(N + b)
 */