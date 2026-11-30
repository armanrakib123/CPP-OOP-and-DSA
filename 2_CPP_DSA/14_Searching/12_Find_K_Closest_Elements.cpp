#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;


class Solution {
public:
    vector<int> findClosestElements(vector<int>& arr, int k, int x) {
        int left = 0;
        int right = arr.size() - k; 
        
        while (left < right) {
            int mid = left + (right - left) / 2;
            
            if (x - arr[mid] > arr[mid + k] - x) {
                left = mid + 1;
            } else {
                right = mid;
            }
        }
        
        return vector<int>(arr.begin() + left, arr.begin() + left + k);
    }
};

int main() {
    vector<int> arr = {1, 2, 3, 4, 5};
    int k = 4, x = 3;
    
    Solution sol;
    vector<int> res = sol.findClosestElements(arr, k, x);
    
    cout << "Closest " << k << " elements to " << x << ":\n";
    for (int num : res) cout << num << " ";
    cout << endl;
    // Output: 1 2 3 4
    
    return 0;
}























/*
 * Problem: 658. Find K Closest Elements (LeetCode Medium) - **FAANG Binary Search & Two Pointers**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি সর্টেড অ্যারে `arr`, দুটি ইন্টিজার `k` এবং `x` দেওয়া আছে। 
 * অ্যারে থেকে `x` এর সবচেয়ে কাছের (closest) `k` টি উপাদান বের করতে হবে।
 * 
 * Optimal Approach (Binary Search to find Window):
 * আমাদের লক্ষ্য হলো `k` সাইজের একটি উইন্ডো (window) বের করা।
 * ১. উইন্ডোর শুরু (left) হতে পারে 0 থেকে `n - k` ইনডেক্স পর্যন্ত।
 * ২. আমরা এই রেঞ্জের ওপর বাইনারি সার্চ চালাব (`left = 0, right = n - k`)।
 * ৩. `mid` বের করব। `mid` হলো সম্ভাব্য উইন্ডোর শুরুর ইনডেক্স।
 *    উইন্ডোটি হবে `[mid, mid + k - 1]`।
 * ৪. আমরা তুলনা করব: `x` কি `arr[mid]` এর বেশি কাছে নাকি `arr[mid + k]` (উইন্ডোর বাইরের প্রথম উপাদান) এর বেশি কাছে?
 *    - `dist_left = x - arr[mid]`
 *    - `dist_right = arr[mid + k] - x`
 *    - যদি `dist_left > dist_right` হয়, তার মানে ডানদিকের উপাদানটি বেশি কাছে। 
 *      তাই উইন্ডোটিকে ডানে সরাতে হবে (`left = mid + 1`)।
 *    - অন্যথায়, বামদিকের উপাদানটি বেশি কাছে (বা সমান), তাই উইন্ডোটিকে বামে সরাতে হবে (`right = mid`)।
 * 
 * Time Complexity: O(log(N - K) + K) - বাইনারি সার্চ + K এলিমেন্ট কপি করা।
 * Space Complexity: O(1)
 */