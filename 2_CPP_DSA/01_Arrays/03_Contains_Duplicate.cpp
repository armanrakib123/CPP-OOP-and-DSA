#include <iostream>
#include <vector>
#include <unordered_set>

using namespace std;

class Solution {
public:
    bool containsDuplicate(vector<int>& nums) {
        // একটি Hash Set তৈরি করছি যেখানে আমরা আগে দেখা সংখ্যাগুলো রাখব
        unordered_set<int> seen; 
        
        // অ্যারের প্রতিটি উপাদানের উপর লুপ চালাচ্ছি
        for (int num : nums) {
            // চেক করছি বর্তমান সংখ্যাটি (num) আগে থেকেই Set এ আছে কি না
            if (seen.find(num) != seen.end()) {
                // যদি থাকে, তার মানে আমরা ডুপ্লিকেট পেয়েছি!
                return true; 
            }
            // যদি না থাকে, তবে বর্তমান সংখ্যাটি Set এ যোগ করছি
            seen.insert(num); 
        }
        
        // পুরো অ্যারে চেক করার পর যদি কোনো ডুপ্লিকেট না পাওয়া যায়
        return false; 
    }
};

int main() {
    Solution sol;
    vector<int> nums1 = {1, 2, 3, 1};
    vector<int> nums2 = {1, 2, 3, 4};
    
    // ফাংশন কল করে রেজাল্ট প্রিন্ট করছি (true মানে 1, false মানে 0)
    cout << "nums1 Contains Duplicate: " << (sol.containsDuplicate(nums1) ? "true" : "false") << endl; // Output: true
    cout << "nums2 Contains Duplicate: " << (sol.containsDuplicate(nums2) ? "true" : "false") << endl; // Output: false
    
    return 0;
}





















/*
 * Problem: 217. Contains Duplicate (LeetCode Easy)
 * 
 * Approach & Intuition:
 * আমাদের চেক করতে হবে অ্যারেতে কোনো সংখ্যা একাধিকবার আছে কি না।
 * 
 * Optimal Approach: Hash Set (unordered_set) ব্যবহার করে আমরা সহজেই O(n) সময়ে চেক করতে পারি।
 * আমরা অ্যারের প্রতিটি সংখ্যা Set এ যোগ করার চেষ্টা করব। 
 * Set-এ ডুপ্লিকেট ভ্যালু রাখা যায় না। তাই যদি দেখি কোনো সংখ্যা আগে থেকেই Set-এ আছে, তার মানে সেটি ডুপ্লিকেট!
 * 
 * Time Complexity: O(n) - একবার ট্রাভার্স করছি এবং Set এ ইনসার্ট বা চেক করতে গড়ে O(1) সময় লাগে।
 * Space Complexity: O(n) - Set এ সর্বোচ্চ n টি উপাদান থাকতে পারে।
 */