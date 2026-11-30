#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    int numRescueBoats(vector<int>& people, int limit) {
        sort(people.begin(), people.end());
        
        int left = 0;
        int right = people.size() - 1;
        int boats = 0;
        
        while (left <= right) {
            // যদি দুজনেই যেতে পারে
            if (people[left] + people[right] <= limit) {
                left++;
                right--;
            } 
            // যদি ভারী লোককে একাই যেতে হয়
            else {
                right--;
            }
            // যেভাবেই হোক একটি নৌকা ব্যবহার করা হয়েছে
            boats++;
        }
        
        return boats;
    }
};

int main() {
    vector<int> people = {3, 2, 2, 1};
    int limit = 3;
    
    Solution sol;
    cout << "Minimum boats needed: " << sol.numRescueBoats(people, limit) << endl; 
    // Output: 3 (Boat 1: 1, 2. Boat 2: 2. Boat 3: 3)
    
    return 0;
}























/*
 * Problem: 881. Boats to Save People (LeetCode Medium) - **FAANG Two Pointers**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু লোকের ওজন `people[i]` দেওয়া আছে। একটি নৌকায় সর্বোচ্চ ২ জন লোক উঠতে পারে এবং নৌকার ধারণক্ষমতা `limit`।
 * সবাইকে উদ্ধার করতে সর্বনিম্ন কয়টি নৌকা লাগবে? (গ্যারান্টি দেওয়া আছে যে কারও ওজন limit এর চেয়ে বেশি নয়)।
 * 
 * Optimal Approach (Greedy + Two Pointers):
 * ১. প্রথমে আমরা লোকদের ওজন অনুযায়ী ছোট থেকে বড় সর্ট করব।
 * ২. দুজন পয়েন্টার নেব: `left` (সবচেয়ে হালকা লোক) এবং `right` (সবচেয়ে ভারী লোক)।
 * ৩. আমরা চেষ্টা করব সবচেয়ে ভারী লোকটির সাথে সবচেয়ে হালকা লোকটিকে এক নৌকায় পাঠাতে (Greedy choice)।
 * ৪. যদি `people[left] + people[right] <= limit` হয়, তবে তারা দুজনেই এক নৌকায় যেতে পারবে। 
 *    তাই `left++` এবং `right--` করব এবং `boats++`।
 * ৫. যদি তাদের দুজনের ওজন লিমিট পার করে যায়, তবে হালকা লোকটি ভারী লোকটির সাথে যেতে পারবে না। 
 *    তাই ভারী লোকটিকে একাই এক নৌকায় পাঠাতে হবে। `right--` এবং `boats++`।
 * 
 * Time Complexity: O(N log N) - সর্টিং এর জন্য।
 * Space Complexity: O(1)
 */