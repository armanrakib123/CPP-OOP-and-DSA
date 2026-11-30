#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
    int majorityElement(vector<int>& nums) {
        int count = 0;
        int candidate = 0;
        
        for (int num : nums) {
            // যদি count 0 হয়, তবে নতুন ক্যান্ডিডেট নির্বাচন করি
            if (count == 0) {
                candidate = num;
            }
            
            // যদি বর্তমান সংখ্যাটি ক্যান্ডিডেটের সমান হয়, তবে count বাড়াই, না হলে কমাই
            if (num == candidate) {
                count++;
            } else {
                count--;
            }
        }
        
        return candidate;
    }
};

int main() {
    Solution sol;
    vector<int> nums = {2, 2, 1, 1, 1, 2, 2};
    
    int result = sol.majorityElement(nums);
    cout << "Majority Element: " << result << endl; // Output: 2
    
    return 0;
}





















/*
 * Problem: 169. Majority Element (LeetCode Easy)
 * 
 * Approach & Intuition:
 * আমাদের এমন একটি উপাদান খুঁজে বের করতে হবে যা অ্যারেতে n/2 বারের বেশি আছে (যেখানে n হলো অ্যারের সাইজ)।
 * প্রশ্নে বলা আছে যে অ্যারেতে সবসময় একটি Majority Element থাকবেই।
 * 
 * Optimal Approach (Boyer-Moore Voting Algorithm):
 * এই অ্যালগরিদমে আমরা একটি 'candidate' এবং একটি 'count' রাখি।
 * শুরুতে প্রথম উপাদানটিকে candidate ধরি এবং count 1 করে দিই।
 * এরপর অ্যারের বাকি উপাদানগুলো স্ক্যান করি:
 * - যদি বর্তমান উপাদানটি candidate এর সমান হয়, তবে count 1 বাড়াই।
 * - যদি ভিন্ন হয়, তবে count 1 কমাই।
 * - যদি count 0 হয়ে যায়, তবে বর্তমান উপাদানটিকে নতুন candidate ধরি এবং count 1 করে দিই।
 * 
 * যেহেতু Majority Element অর্ধেকের বেশি বার আছে, তাই শেষ পর্যন্ত তার count কখনোই 0 এর নিচে গিয়ে অন্য কোনো candidate কে জিততে দেবে না।
 * 
 * Time Complexity: O(n) - একবার ট্রাভার্স করছি।
 * Space Complexity: O(1) - ইন-প্লেস সমাধান, অতিরিক্ত স্পেস নেই।
 */