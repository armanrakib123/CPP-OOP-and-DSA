#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
private:
    bool canPlace(vector<int>& position, int m, int min_dist) {
        int balls_placed = 1;
        int last_placed_pos = position[0];
        
        for (int i = 1; i < position.size(); i++) {
            if (position[i] - last_placed_pos >= min_dist) {
                balls_placed++;
                last_placed_pos = position[i];
                
                if (balls_placed == m) {
                    return true;
                }
            }
        }
        
        return false; 
    }

public:
    int maxDistance(vector<int>& position, int m) {
        sort(position.begin(), position.end());
        
        int left = 1;
        int right = position.back() - position.front();
        int ans = -1;
        
        while (left <= right) {
            int mid = left + (right - left) / 2;
            
            if (canPlace(position, m, mid)) {
                ans = mid;     
                left = mid + 1;  
            } else {
                right = mid - 1; 
            }
        }
        
        return ans;
    }
};

int main() {
    vector<int> position = {1, 2, 3, 4, 7};
    int m = 3;
    
    Solution sol;
    cout << "Maximized Minimum Magnetic Force: " << sol.maxDistance(position, m) << endl; 
    // Output: 3 (Place balls at 1, 4, 7. Minimum distance is 3)
    
    return 0;
}
























/*
 * Problem: 1552. Magnetic Force Between Two Balls (LeetCode Medium) - **FAANG Aggressive Cows**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আপনার কাছে কিছু ঝুড়ির পজিশন (position) দেওয়া আছে এবং `m` টি বল আছে।
 * আপনাকে বলগুলোকে এমনভাবে ঝুড়িতে রাখতে হবে যেন যেকোনো দুটি বলের মধ্যকার "ন্যূনতম দূরত্ব" (Minimum Distance) সর্বোচ্চ (Maximize) হয়!
 * (এটি স্পোজ এর বিখ্যাত "Aggressive Cows" প্রবলেমের হুবহু কপি)।
 * 
 * Optimal Approach (Binary Search on Answer):
 * ১. প্রথমে ঝুড়ির পজিশনগুলোকে সর্ট (sort) করব।
 * ২. দূরত্বের রেঞ্জ:
 *    - সর্বনিম্ন দূরত্ব: `1`
 *    - সর্বোচ্চ দূরত্ব: `position.back() - position.front()` (প্রথম এবং শেষ ঝুড়ির দূরত্ব)।
 * ৩. আমরা এই দূরত্বের ওপর বাইনারি সার্চ চালাব। `mid` কে ধরে নেব আমাদের কাঙ্ক্ষিত "ন্যূনতম দূরত্ব"।
 * ৪. `canPlace()` ফাংশন দিয়ে চেক করব: আমরা কি প্রতিটি বলের মাঝে অন্তত `mid` দূরত্ব বজায় রেখে `m` টি বল রাখতে পারি?
 *    - প্রথম বলটি সব সময় প্রথম ঝুড়িতে (`position[0]`) রাখব (Greedy choice)।
 *    - এরপর লুপ চালিয়ে দেখব পরবর্তী কোন ঝুড়ির দূরত্ব আগের বলটি থেকে `mid` বা তার বেশি। সেখানে পরবর্তী বলটি রাখব।
 * ۵. যদি `m` টি বল রাখা সম্ভব হয়, তবে আমরা দূরত্ব আরও বাড়ানোর চেষ্টা করব (`left = mid + 1`)। 
 *    এটি আমাদের "সর্বোচ্চ" ন্যূনতম দূরত্ব বের করতে সাহায্য করবে।
 * ৬. সম্ভব না হলে দূরত্ব কমাতে হবে (`right = mid - 1`)।
 * 
 * Time Complexity: O(N log N) [সর্টিং] + O(N log D) [বাইনারি সার্চ, D = ম্যাক্স দূরত্ব]
 * Space Complexity: O(1)
 */