#include <iostream>
#include <vector>
#include <unordered_set>

using namespace std;


class Solution {
public:
    vector<int> intersection(vector<int>& nums1, vector<int>& nums2) {
        unordered_set<int> set1(nums1.begin(), nums1.end()); // nums1 থেকে সেট বানানো
        unordered_set<int> resultSet;
        
        for (int num : nums2) {
            // যদি nums2 এর উপাদানটি set1 এ পাওয়া যায়
            if (set1.find(num) != set1.end()) {
                resultSet.insert(num); // কমন উপাদানের সেটে রাখা
            }
        }
        
        // সেট থেকে ভেক্টরে কনভার্ট করে রিটার্ন
        return vector<int>(resultSet.begin(), resultSet.end());
    }
};

int main() {
    vector<int> nums1 = {4, 9, 5};
    vector<int> nums2 = {9, 4, 9, 8, 4};
    
    Solution sol;
    vector<int> res = sol.intersection(nums1, nums2);
    
    cout << "Intersection: ";
    for (int num : res) cout << num << " ";
    cout << endl;
    // Output: 4 9 (বা 9 4)
    
    return 0;
}






























/*
 * Problem: 349. Intersection of Two Arrays (LeetCode Easy) - **FAANG Basic Hash Set**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * দুটি অ্যারে `nums1` এবং `nums2` দেওয়া আছে। 
 * তাদের মধ্যে কমন (common / intersection) উপাদানগুলো বের করতে হবে। 
 * রেজাল্টের উপাদানগুলো ইউনিক (unique) হতে হবে, অর্থাৎ ডুপ্লিকেট থাকা যাবে না।
 * 
 * Optimal Approach (Hash Set):
 * ১. `nums1` এর সবগুলো উপাদান একটি আনঅর্ডারড সেট (Hash Set) `set1` এ রাখব (এতে সব ইউনিক হয়ে যাবে)।
 * ২. আরেকটি সেট `resultSet` নেব কমন উপাদানগুলো রাখার জন্য (যাতে রেজাল্টেও ডুপ্লিকেট না আসে)।
 * ৩. এরপর `nums2` এর উপর লুপ চালাব এবং চেক করব উপাদানটি কি `set1` এ আছে?
 * ৪. যদি থাকে, তবে তা কমন উপাদান! সেটি `resultSet` এ ইনসার্ট করব।
 * ৫. শেষে `resultSet` থেকে উপাদানগুলো একটি ভেক্টরে নিয়ে রিটার্ন করব।
 * 
 * Time Complexity: O(N + M) - দুটি অ্যারের সাইজ।
 * Space Complexity: O(N) - set1 এর জন্য।
 */