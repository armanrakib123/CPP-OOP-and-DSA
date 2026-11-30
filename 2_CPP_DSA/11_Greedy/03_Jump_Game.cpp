#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    bool canJump(vector<int>& nums) {
        int max_reach = 0; // সর্বোচ্চ কতদূর পৌঁছানো সম্ভব
        int n = nums.size();
        
        for (int i = 0; i < n; i++) {
            // যদি বর্তমান ইনডেক্সটি আমার সর্বোচ্চ রীচের বাইরে হয়
            if (i > max_reach) {
                return false; 
            }
            
            // বর্তমান ইনডেক্স থেকে লাফ দিয়ে কি রীচ বাড়ানো যায়?
            max_reach = max(max_reach, i + nums[i]);
            
            // যদি রীচ শেষ ইনডেক্সকে পার করে যায় (Optimization)
            if (max_reach >= n - 1) {
                return true;
            }
        }
        
        return true;
    }
};

int main() {
    vector<int> nums1 = {2, 3, 1, 1, 4};
    vector<int> nums2 = {3, 2, 1, 0, 4};
    
    Solution sol;
    cout << "Can Jump (nums1)? " << (sol.canJump(nums1) ? "Yes" : "No") << endl; // Output: Yes
    cout << "Can Jump (nums2)? " << (sol.canJump(nums2) ? "Yes" : "No") << endl; // Output: No (0 তে আটকে যাবে)
    
    return 0;
}






















/*
 * Problem: 55. Jump Game (LeetCode Medium) - **FAANG Classic Greedy**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি ইন্টিজার অ্যারে দেওয়া আছে। প্রতিটি মান নির্দেশ করে আপনি ওই পজিশন থেকে সর্বোচ্চ কত ঘর লাফ (jump) দিতে পারবেন।
 * আপনি 0-তম ইনডেক্স থেকে শুরু করেছেন। অ্যারের একেবারে শেষ ইনডেক্সে পৌঁছানো সম্ভব কিনা তা বের করতে হবে।
 * 
 * Optimal Approach (Greedy):
 * ১. আমরা ট্র্যাক করব আমরা সর্বোচ্চ কতদূর পর্যন্ত পৌঁছাতে পারি (`max_reach`)। শুরুতে এটি 0।
 * ২. প্রতিটি ইনডেক্স `i` তে যাওয়ার সময় আমরা চেক করব: "আমি কি আদৌ এই `i`-তে আসতে পারি?"
 *    যদি `i > max_reach` হয়, তার মানে এখানে আসার আগেই আমার লাফ শেষ হয়ে গেছে। তাই পৌঁছানো সম্ভব নয় (False)।
 * ৩. যদি পৌঁছানো যায়, তবে আমরা দেখব এই সেল থেকে লাফ দিলে আগের `max_reach` কে ছাড়িয়ে যাওয়া যায় কিনা।
 *    `max_reach = max(max_reach, i + nums[i])`।
 * ৪. যদি কোনো এক সময় `max_reach` অ্যারের শেষ ইনডেক্সকে পার হয়ে যায়, তার মানে পৌঁছানো সম্ভব।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(1)
 */