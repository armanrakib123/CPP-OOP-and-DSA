#include <iostream>
#include <vector>

using namespace std;


class Solution {
public:
    int singleNonDuplicate(vector<int>& nums) {
        int left = 0;
        int right = nums.size() - 1;
        
        while (left < right) {
            int mid = left + (right - left) / 2;
            
            if (mid % 2 == 1) {
                mid--;
            }
            
            if (nums[mid] == nums[mid + 1]) {
                left = mid + 2;
            } 
            else {
                right = mid;
            }
        }
        
        return nums[left];
    }
};

int main() {
    vector<int> nums = {1, 1, 2, 3, 3, 4, 4, 8, 8};
    
    Solution sol;
    cout << "Single Element is: " << sol.singleNonDuplicate(nums) << endl; 
    // Output: 2
    
    return 0;
}
























/*
 * Problem: 540. Single Element in a Sorted Array (LeetCode Medium) - **FAANG XOR/Binary Search**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি সর্টেড অ্যারে দেওয়া আছে যেখানে প্রতিটি উপাদান ঠিক ২ বার আছে, শুধু একটি বাদে। 
 * সেই সিঙ্গেল উপাদানটি O(log N) সময়ে বের করতে হবে।
 * 
 * Optimal Approach (Binary Search on Pairs):
 * যেহেতু অ্যারেটি সর্টেড এবং উপাদানগুলো জোড়ায় জোড়ায় (pairs) থাকে, তাই একটি সুন্দর প্যাটার্ন তৈরি হয়।
 * সিঙ্গেল উপাদানটির আগে: প্রতিটি জোড়ার প্রথম উপাদানটি জোড় (even) ইনডেক্সে থাকে এবং দ্বিতীয়টি বিজোড় (odd) ইনডেক্সে থাকে।
 * সিঙ্গেল উপাদানটির পরে: প্যাটার্নটি উল্টে যায় (জোড়ার প্রথম উপাদানটি বিজোড় ইনডেক্সে চলে যায়)।
 * 
 * ১. `mid` বের করব।
 * ২. আমরা চাই `mid` সব সময় জোড় (even) ইনডেক্স হোক। যদি `mid` বিজোড় হয়, তবে তাকে ১ কমিয়ে জোড় বানাব (`mid--`)।
 * ৩. এরপর চেক করব `nums[mid] == nums[mid + 1]` কিনা।
 * ৪. যদি সমান হয়, তার মানে আমরা সিঙ্গেল উপাদানের বামে আছি (প্যাটার্ন ঠিক আছে)। তাই `left = mid + 2`।
 * ৫. যদি সমান না হয়, তার মানে আমরা সিঙ্গেল উপাদানের ডানে আছি (বা `mid` নিজেই সিঙ্গেল উপাদান)। তাই `right = mid`।
 * 
 * Time Complexity: O(log N)
 * Space Complexity: O(1)
 */