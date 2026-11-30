#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
    int findDuplicate(vector<int>& nums) {
        // Phase 1: Cycle Detection
        int slow = nums[0];
        int fast = nums[0];
        
        do {
            slow = nums[slow];           // এক ধাপ
            fast = nums[nums[fast]];     // দুই ধাপ
        } while (slow != fast);          // মিলিত হওয়া পর্যন্ত চলবে
        
        // Phase 2: Find the entrance to the cycle (The duplicate number)
        fast = nums[0]; // fast কে শুরুতে নিয়ে আসলাম
        
        while (slow != fast) {
            slow = nums[slow];           // এক ধাপ
            fast = nums[fast];           // এক ধাপ
        }
        
        return slow; // অথবা fast, কারণ তারা এখন ডুপ্লিকেট সংখ্যায় মিলিত হয়েছে
    }
};

int main() {
    Solution sol;
    vector<int> nums = {1, 3, 4, 2, 2};
    
    int duplicate = sol.findDuplicate(nums);
    cout << "Duplicate Number: " << duplicate << endl; // Output: 2
    
    return 0;
}




















/*
 * Problem: 287. Find the Duplicate Number (LeetCode Medium)
 * 
 * Approach & Intuition:
 * অ্যারেতে n + 1 টি সংখ্যা আছে এবং সংখ্যাগুলো 1 থেকে n এর মধ্যে।
 * শর্ত অনুযায়ী, কমপক্ষে একটি সংখ্যা একাধিকবার আছে (ডুপ্লিকেট)। আমাদের সেটি বের করতে হবে।
 * শর্ত: অ্যারে মডিফাই (modify) করা যাবে না এবং Space Complexity O(1) হতে হবে।
 * 
 * Optimal Approach (Floyd's Tortoise and Hare / Cycle Detection):
 * এটি Linked List Cycle Detection এর মতো। 
 * আমরা অ্যারের মানগুলোকে পয়েন্টার (বা পরবর্তী ইনডেক্স) হিসেবে চিন্তা করতে পারি। 
 * যেহেতু ডুপ্লিকেট আছে, তাই একাধিক ইনডেক্স একই ভ্যালুর দিকে নির্দেশ করবে, যা একটি সাইকেল (cycle) তৈরি করবে।
 * আমরা দুটি পয়েন্টার (slow এবং fast) ব্যবহার করব। slow এক ধাপ এগোবে, fast দুই ধাপ এগোবে। 
 * তারা একসময় সাইকেলের ভেতর মিলিত হবে।
 * এরপর আমরা fast কে শুরুতে নিয়ে আসব এবং slow ও fast উভয়কেই এক ধাপ করে এগোব। 
 * তারা যেখানে মিলিত হবে, সেটিই হলো সাইকেলের শুরু (অর্থাৎ ডুপ্লিকেট সংখ্যাটি)।
 * 
 * Time Complexity: O(n) - লিনিয়ার টাইম।
 * Space Complexity: O(1) - কোনো অতিরিক্ত স্পেস নেই।
 */