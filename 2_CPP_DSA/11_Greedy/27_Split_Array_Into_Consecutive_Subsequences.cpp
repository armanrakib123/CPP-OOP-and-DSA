#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;


class Solution {
public:
    bool isPossible(vector<int>& nums) {
        unordered_map<int, int> freqMap;
        unordered_map<int, int> appendMap;
        
        for (int num : nums) {
            freqMap[num]++;
        }
        
        for (int num : nums) {
            if (freqMap[num] == 0) continue;
            
            // অপশন ১: আগের কোনো সিকোয়েন্সের সাথে যুক্ত হওয়া
            if (appendMap[num] > 0) {
                appendMap[num]--;
                appendMap[num + 1]++;
            } 
            // অপশন ২: নতুন একটি 3-লেন্থের সিকোয়েন্স শুরু করা
            else if (freqMap[num + 1] > 0 && freqMap[num + 2] > 0) {
                freqMap[num + 1]--;
                freqMap[num + 2]--;
                appendMap[num + 3]++;
            } 
            // কোনো অপশনই কাজ না করলে
            else {
                return false;
            }
            
            freqMap[num]--; // বর্তমান সংখ্যাটি ব্যবহার করা হলো
        }
        
        return true;
    }
};

int main() {
    vector<int> nums = {1, 2, 3, 3, 4, 5};
    
    Solution sol;
    cout << "Is possible? " << (sol.isPossible(nums) ? "Yes" : "No") << endl; 
    // Output: Yes (1,2,3 and 3,4,5)
    
    return 0;
}



















/*
 * Problem: 659. Split Array into Consecutive Subsequences (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি সর্টেড অ্যারে দেওয়া আছে। 
 * একে কি এমন কয়েকটি সাবসিকোয়েন্সে ভাগ করা সম্ভব, 
 * যেন প্রতিটি সাবসিকোয়েন্সে অন্তত ৩টি উপাদান থাকে এবং সেগুলো পরপর (consecutive) হয় (যেমন 1, 2, 3)?
 * 
 * Optimal Approach (Greedy with Two HashMaps):
 * ১. `freqMap`: প্রতিটি সংখ্যার বর্তমান কাউন্ট ট্র্যাক করবে।
 * ২. `appendMap`: কোনো সাবসিকোয়েন্স শেষ হওয়ার পর, তার পরের কাঙ্ক্ষিত সংখ্যাটি ট্র্যাক করবে। 
 *    (যেমন: 1, 2, 3 শেষ হলে `appendMap[4]++` হবে, কারণ কেউ 4 পেলে সে আগের সাবসিকোয়েন্সের সাথে যুক্ত হতে পারবে)।
 * ৩. অ্যারের উপর দিয়ে লুপ চালাব:
 *    - যদি সংখ্যাটির ফ্রিকোয়েন্সি 0 হয়, স্কিপ করব।
 *    - (Greedy 1): যদি `appendMap[num] > 0` হয়, তবে এই সংখ্যাটিকে আগের কোনো সাবসিকোয়েন্সের সাথে জুড়ে দেব।
 *      `appendMap[num]--`, `appendMap[num + 1]++`, `freqMap[num]--`।
 *    - (Greedy 2): যদি আগের কোনো সিকোয়েন্স না থাকে, তবে নতুন একটি 3-লেন্থের সিকোয়েন্স তৈরি করার চেষ্টা করব (`num`, `num+1`, `num+2`)।
 *      যদি থাকে, তবে তাদের ফ্রিকোয়েন্সি 1 করে কমাব এবং `appendMap[num + 3]++` করব।
 *    - যদি এই দুটির কোনোটিই সম্ভব না হয়, তবে রিটার্ন False।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(N)
 */