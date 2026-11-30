#include <iostream>
#include <vector>
#include <unordered_set>
#include <algorithm>

using namespace std;


class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        if (nums.empty()) return 0;
        
        unordered_set<int> numSet(nums.begin(), nums.end());
        int longestStreak = 0;
        
        for (int num : numSet) {
            // যদি (num - 1) সেটে না থাকে, তার মানে এটি একটি সিকোয়েন্সের শুরু
            if (numSet.find(num - 1) == numSet.end()) {
                int currentNum = num;
                int currentStreak = 1;
                
                // সামনের দিকে কতদূর যাওয়া যায় চেক করো
                while (numSet.find(currentNum + 1) != numSet.end()) {
                    currentNum++;
                    currentStreak++;
                }
                
                longestStreak = max(longestStreak, currentStreak);
            }
        }
        
        return longestStreak;
    }
};

int main() {
    vector<int> nums = {100, 4, 200, 1, 3, 2};
    
    Solution sol;
    cout << "Longest Consecutive Sequence length: " << sol.longestConsecutive(nums) << endl; 
    // Output: 4
    
    return 0;
}






























/*
 * Problem: 128. Longest Consecutive Sequence (LeetCode Medium) - **FAANG Favorite O(N) Hashing**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি আনসর্টেড অ্যারে দেওয়া আছে। 
 * এর ভেতর থেকে সবচেয়ে বড় "ধারাবাহিক" (consecutive) সংখ্যার সিকোয়েন্স বের করতে হবে।
 * যেমন: [100, 4, 200, 1, 3, 2] এর মধ্যে সবচেয়ে বড় সিকোয়েন্স হলো [1, 2, 3, 4], যার দৈর্ঘ্য 4।
 * শর্ত হলো: Time Complexity O(N) হতে হবে। (তাই সর্ট করা যাবে না)।
 * 
 * Optimal Approach (Hash Set / Sequence Building):
 * ১. প্রথমে সবগুলো সংখ্যা একটি Hash Set এ রাখব। (এতে O(1) এ সার্চ করা যাবে)।
 * ২. এরপর অ্যারের প্রতিটি সংখ্যার জন্য লুপ চালাব।
 * ৩. আমরা শুধু সেই সংখ্যাগুলো থেকেই গোনা (count) শুরু করব, যারা একটি সিকোয়েন্সের **প্রথম সংখ্যা**।
 *    - বুঝব কীভাবে? যদি বর্তমান সংখ্যা `num` এর আগের সংখ্যাটি `num - 1` সেটে **না থাকে**, 
 *      তার মানে `num` থেকেই একটি সিকোয়েন্স শুরু হতে পারে!
 * ৪. যদি এটি শুরু হয়, তবে একটি while লুপ চালিয়ে দেখব `num + 1`, `num + 2` ইত্যাদি সেটে আছে কিনা। 
 *    ততক্ষণ সিকোয়েন্সের দৈর্ঘ্য বাড়াতে থাকব।
 * ৫. এভাবে সবচেয়ে বড় দৈর্ঘ্যটি সেভ করব।
 * 
 * Time Complexity: O(N) - কারণ প্রতিটি সংখ্যা সেটে ইনসার্ট হতে O(1) লাগে, এবং while লুপটি 
 *                   সব মিলিয়ে পুরো অ্যারের জন্য সর্বোচ্চ N বারই চলবে (শুধু স্টার্ট পয়েন্ট থেকে ঢোকে বলে)।
 * Space Complexity: O(N) - সেটের জন্য।
 */