#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    void bucketSort(vector<float>& arr) {
        int n = arr.size();
        if (n <= 0) return;
        
        vector<vector<float>> buckets(n);
        
        for (int i = 0; i < n; i++) {
            int bucketIndex = n * arr[i]; 
            if (bucketIndex >= n) bucketIndex = n - 1; 
            
            buckets[bucketIndex].push_back(arr[i]);
        }
        
        for (int i = 0; i < n; i++) {
            sort(buckets[i].begin(), buckets[i].end());
        }
        
        int index = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < buckets[i].size(); j++) {
                arr[index++] = buckets[i][j];
            }
        }
    }
};

int main() {
    vector<float> arr = {0.897, 0.565, 0.656, 0.1234, 0.665, 0.3434};
    
    Solution sol;
    sol.bucketSort(arr);
    
    cout << "Bucket Sorted Array: ";
    for (float num : arr) cout << num << " ";
    cout << endl;
    // Output: 0.1234 0.3434 0.565 0.656 0.665 0.897
    
    return 0;
}





















/*
 * Problem: Bucket Sort (Sorting Algorithm)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * বাকেট সর্ট হলো এমন একটি অ্যালগরিদম যেখানে আমরা উপাদানগুলোকে বিভিন্ন "বাকেট" (bucket) বা ঝুড়িতে ভাগ করে দিই। 
 * প্রতিটি বাকেটকে আলাদাভাবে সর্ট করি (যেমন Insertion Sort বা C++ এর `std::sort` দিয়ে) 
 * এবং শেষে সবগুলো বাকেটকে জোড়া লাগিয়ে দিই।
 * এটি সাধারণত তখনই ভালো কাজ করে যখন উপাদানের মানগুলো একটি নির্দিষ্ট রেঞ্জের মধ্যে সমানভাবে (uniformly) বিন্যস্ত থাকে। 
 * (যেমন 0.0 থেকে 1.0 এর মধ্যে ফ্লোটিং পয়েন্ট সংখ্যা)।
 * 
 * Optimal Approach (For elements in range [0.0, 1.0)):
 * ১. `n` টি খালি বাকেট (vector of vectors) বানাব।
 * ২. প্রতিটি উপাদানের জন্য `index = arr[i] * n` হিসাব করে তাকে সেই বাকেটে রাখব।
 * ৩. প্রতিটি বাকেটকে আলাদাভাবে সর্ট করব।
 * ৪. সবগুলো বাকেটের মান ক্রমানুসারে মূল অ্যারেতে কপি করব।
 * 
 * Time Complexity: 
 *   - Average Case: O(N + K) (যেখানে K বাকেটের সংখ্যা)
 *   - Worst Case: O(N^2) (যদি সব উপাদান একই বাকেটে পড়ে)
 * Space Complexity: O(N + K)
 */