#include <iostream>
#include <vector>

using namespace std;


class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        if (nums.empty()) return 0;
        
        int insertIndex = 1; // প্রথম উপাদানটি ইউনিক, তাই 1 থেকে শুরু করছি
        
        for (int i = 1; i < nums.size(); i++) {
            // যদি বর্তমান সংখ্যা আগের সংখ্যার চেয়ে আলাদা হয়, তবে এটি ইউনিক
            if (nums[i] != nums[i - 1]) {
                nums[insertIndex] = nums[i]; // ইউনিক সংখ্যাটিকে সঠিক জায়গায় বসাচ্ছি
                insertIndex++; // ইনডেক্স বাড়িয়ে দিচ্ছি
            }
        }
        
        // insertIndex হলো ইউনিক উপাদানের সংখ্যা
        return insertIndex;
    }
};

int main() {
    Solution sol;
    vector<int> nums = {0, 0, 1, 1, 1, 2, 2, 3, 3, 4};
    
    int uniqueCount = sol.removeDuplicates(nums);
    
    cout << "Number of unique elements: " << uniqueCount << endl; // Output: 5
    cout << "Array after removing duplicates: [";
    for (int i = 0; i < uniqueCount; i++) {
        cout << nums[i] << (i == uniqueCount - 1 ? "" : ", ");
    }
    cout << "]" << endl; // Output: [0, 1, 2, 3, 4]
    
    return 0;
}























/*
 * Problem: 26. Remove Duplicates from Sorted Array (LeetCode Easy)
 * 
 * Approach & Intuition:
 * একটি sorted (সাজানো) অ্যারে থেকে ডুপ্লিকেট উপাদানগুলো সরিয়ে ফেলতে হবে (in-place) যাতে প্রতিটি উপাদান একবারই থাকে। 
 * এবং কতগুলো ইউনিক (unique) উপাদান আছে তা রিটার্ন করতে হবে।
 * 
 * Optimal Approach (Two Pointers):
 * যেহেতু অ্যারেটি সর্টেড, তাই ডুপ্লিকেটগুলো পাশাপাশি থাকবে। 
 * আমরা একটি পয়েন্টার (insertIndex) রাখব যা নির্দেশ করবে পরবর্তী ইউনিক সংখ্যা কোথায় বসবে।
 * প্রথম উপাদানটি সবসময় ইউনিক, তাই insertIndex 1 থেকে শুরু হবে। 
 * আমরা 1 থেকে শেষ পর্যন্ত ট্রাভার্স করব, যদি দেখি বর্তমান উপাদানটি আগের উপাদানের চেয়ে ভিন্ন, তার মানে এটি একটি নতুন ইউনিক উপাদান। 
 * তখন এটিকে insertIndex এ বসাব এবং insertIndex এক বাড়াব।
 * 
 * Time Complexity: O(n) - একবার ট্রাভার্স করছি।
 * Space Complexity: O(1) - ইন-প্লেস সমাধান, অতিরিক্ত স্পেস নেই।
 */