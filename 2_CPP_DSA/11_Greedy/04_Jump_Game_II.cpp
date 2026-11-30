#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    int jump(vector<int>& nums) {
        int jumps = 0;
        int current_end = 0; // বর্তমান লাফের সীমানা
        int farthest = 0;    // পরবর্তী লাফের সর্বোচ্চ সীমানা
        
        // n-1 পর্যন্ত লুপ, কারণ শেষ ঘরে পৌঁছানোর পর আর লাফের দরকার নেই
        for (int i = 0; i < nums.size() - 1; i++) {
            // এই রেঞ্জের মধ্যে থেকে সবচেয়ে দূর কোথায় যাওয়া যায়
            farthest = max(farthest, i + nums[i]);
            
            // যখন বর্তমান লাফের সীমানায় পৌঁছে যাব, তখন আরেকটি লাফ দিতে হবে
            if (i == current_end) {
                jumps++;
                current_end = farthest; // নতুন সীমানা আপডেট
                
                // যদি নতুন সীমানা শেষ ঘরকে পার করে যায়, তবে আগেই ব্রেক করা যায়
                if (current_end >= nums.size() - 1) {
                    break;
                }
            }
        }
        
        return jumps;
    }
};

int main() {
    vector<int> nums = {2, 3, 1, 1, 4};
    
    Solution sol;
    cout << "Minimum Jumps: " << sol.jump(nums) << endl; 
    // Output: 2 (Index 0 -> Index 1 -> Index 4)
    
    return 0;
}




















/*
 * Problem: 45. Jump Game II (LeetCode Medium) - **FAANG Greedy**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * এবার গ্যারান্টি দেওয়া আছে যে আপনি শেষ ইনডেক্সে পৌঁছাতে পারবেন। 
 * আপনাকে বের করতে হবে শেষ ইনডেক্সে পৌঁছাতে *সর্বনিম্ন* কয়টি লাফ (minimum jumps) দিতে হবে।
 * 
 * Optimal Approach (Greedy - Range Tracking):
 * এখানে আমরা লেভেল (Level) বা রেঞ্জ ভিত্তিক লাফ হিসাব করব।
 * ১. `current_end`: আমি বর্তমান লাফটি দিয়ে সর্বোচ্চ কতদূর পৌঁছাতে পারব।
 * ২. `farthest`: আমি বর্তমান লাফটি দিয়ে যতগুলো সেলে যেতে পারি, সেখান থেকে পরবর্তী লাফে সর্বোচ্চ কতদূর যাওয়া যাবে।
 * 
 * যখন লুপ চালাতে চালাতে আমরা `current_end` এ পৌঁছাব, তার মানে আমাদের একটি লাফ সম্পন্ন হয়েছে (`jumps++`)। 
 * তখন আমাদের পরবর্তী লাফের নতুন সীমানা হবে `farthest`।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(1)
 */