#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;


class Solution {
private:
    static bool compare(string& a, string& b) {
        // দুটি স্ট্রিংকে দুইভাবে জোড়া লাগিয়ে তুলনা
        return a + b > b + a;
    }

public:
    string largestNumber(vector<int>& nums) {
        vector<string> str_nums;
        for (int num : nums) {
            str_nums.push_back(to_string(num));
        }
        
        // কাস্টম কম্পারেটর দিয়ে সর্ট
        sort(str_nums.begin(), str_nums.end(), compare);
        
        // যদি সবচেয়ে বড় সংখ্যাটিই 0 হয়, তবে পুরোটাই 0
        if (str_nums[0] == "0") {
            return "0";
        }
        
        string result = "";
        for (string s : str_nums) {
            result += s;
        }
        
        return result;
    }
};

int main() {
    vector<int> nums = {3, 30, 34, 5, 9};
    
    Solution sol;
    cout << "Largest Number: " << sol.largestNumber(nums) << endl; 
    // Output: 9534330
    
    return 0;
}


























/*
 * Problem: 179. Largest Number (LeetCode Medium) - **FAANG Custom Sorting**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু নন-নেগেটিভ ইন্টিজারের একটি অ্যারে দেওয়া আছে। এদেরকে এমনভাবে পাশাপাশি সাজাতে হবে 
 * যেন এদের দিয়ে গঠিত সংখ্যাটি সবচেয়ে বড় (Largest) হয়। 
 * যেমন: [3, 30, 34, 5, 9] -> "9534330"
 * 
 * Optimal Approach (Custom Sort using Strings):
 * ১. প্রথমে সবগুলো সংখ্যাকে স্ট্রিংয়ে কনভার্ট করে নেব।
 * ২. এরপর `std::sort` ব্যবহার করে সর্ট করব। কিন্তু আমাদের একটি কাস্টম কম্পারেটর (Comparator) ফাংশন লাগবে।
 * ৩. কম্পারেটর লজিক: দুটি স্ট্রিং `a` এবং `b` এর জন্য আমরা দেখব `a + b` বড় নাকি `b + a` বড়?
 *    (যেমন: a="3", b="30" হলে a+b = "330" এবং b+a = "303"। যেহেতু "330" > "303", তাই a কে আগে রাখতে হবে)।
 * ৪. সর্ট করার পর সবগুলো স্ট্রিং জোড়া লাগিয়ে দেব।
 * 5. এজ কেস (Edge Case): যদি সর্ট করার পর প্রথম স্ট্রিংটি "0" হয় (যেমন ইনপুট [0, 0]), 
 *    তবে উত্তর "00" না হয়ে "0" হতে হবে।
 * 
 * Time Complexity: O(N log N * L) (যেখানে L হলো স্ট্রিংগুলোর গড় দৈর্ঘ্য)
 * Space Complexity: O(N * L) (স্ট্রিংয়ে কনভার্ট করার জন্য)
 */