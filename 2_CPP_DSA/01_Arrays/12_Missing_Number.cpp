#include <iostream>
#include <vector>

using namespace std;


class Solution {
public:
    int missingNumber(vector<int>& nums) {
        int n = nums.size();
        
        // 0 থেকে n পর্যন্ত সংখ্যার প্রত্যাশিত যোগফল (Expected Sum)
        int expectedSum = n * (n + 1) / 2;
        
        // অ্যারেতে থাকা সংখ্যাগুলোর আসল যোগফল (Actual Sum)
        int actualSum = 0;
        for (int num : nums) {
            actualSum += num;
        }
        
        // প্রত্যাশিত যোগফল থেকে আসল যোগফল বিয়োগ করলেই মিসিং সংখ্যাটি পাওয়া যাবে
        return expectedSum - actualSum;
    }
};

int main() {
    Solution sol;
    vector<int> nums = {3, 0, 1};
    
    int missing = sol.missingNumber(nums);
    cout << "Missing Number: " << missing << endl; // Output: 2
    
    return 0;
}
























/*
 * Problem: 268. Missing Number (LeetCode Easy)
 * 
 * Approach & Intuition:
 * একটি অ্যারেতে 0 থেকে n পর্যন্ত (n হলো অ্যারের সাইজ) সংখ্যাগুলো থাকার কথা, কিন্তু একটি সংখ্যা মিসিং আছে।
 * আমাদের সেই মিসিং সংখ্যাটি খুঁজে বের করতে হবে।
 * 
 * Optimal Approach 1 (Math):
 * আমরা জানি, প্রথম n টি স্বাভাবিক সংখ্যার যোগফল = n * (n + 1) / 2
 * আমরা অ্যারের বর্তমান সব উপাদানের যোগফল বের করব এবং ওই সূত্র থেকে পাওয়া যোগফল থেকে বিয়োগ করব।
 * তাহলেই মিসিং সংখ্যাটি পেয়ে যাব!
 * 
 * Optimal Approach 2 (Bit Manipulation - XOR):
 * যেকোনো সংখ্যাকে তার নিজের সাথে XOR করলে 0 হয় (a ^ a = 0)।
 * আমরা 0 থেকে n পর্যন্ত সব সংখ্যার XOR করব এবং অ্যারের সব উপাদানের সাথেও XOR করব।
 * যে সংখ্যাগুলো উপস্থিত আছে সেগুলো দুবার করে XOR হয়ে 0 হয়ে যাবে, এবং খন মিসিং সংখ্যাটিই অবশিষ্ট থাকবে।
 * (এখানে আমরা Math approach টাই দেখাচ্ছি কারণ এটি খুবই সহজ এবং জনপ্রিয়)
 * 
 * Time Complexity: O(n) - একবার ট্রাভার্স করছি।
 * Space Complexity: O(1) - ইন-প্লেস সমাধান।
 */