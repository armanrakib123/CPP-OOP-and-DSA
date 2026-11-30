#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;


class Solution {
public:
    int maximumGap(vector<int>& nums) {
        int n = nums.size();
        if (n < 2) return 0;
        
        int min_val = *min_element(nums.begin(), nums.end());
        int max_val = *max_element(nums.begin(), nums.end());
        
        // যদি সবগুলো উপাদান সমান হয়
        if (min_val == max_val) return 0;
        
        // বাকেট সাইজ এবং বাকেটের সংখ্যা
        int bucket_size = max(1, (max_val - min_val) / (n - 1));
        int num_buckets = (max_val - min_val) / bucket_size + 1;
        
        vector<int> bucket_min(num_buckets, INT_MAX);
        vector<int> bucket_max(num_buckets, INT_MIN);
        
        // প্রতিটি উপাদান বাকেটে রাখা
        for (int num : nums) {
            int bucket_idx = (num - min_val) / bucket_size;
            bucket_min[bucket_idx] = min(bucket_min[bucket_idx], num);
            bucket_max[bucket_idx] = max(bucket_max[bucket_idx], num);
        }
        
        int max_gap = 0;
        int prev_max = min_val; // পূর্ববর্তী বাকেটের সর্বোচ্চ মান
        
        // বাকেটগুলোর মধ্যে গ্যাপ বের করা
        for (int i = 0; i < num_buckets; i++) {
            // যদি বাকেটটি খালি হয়
            if (bucket_min[i] == INT_MAX) continue;
            
            // বর্তমান বাকেটের সর্বনিম্ন মানের সাথে পূর্ববর্তী বাকেটের সর্বোচ্চ মানের পার্থক্য
            max_gap = max(max_gap, bucket_min[i] - prev_max);
            
            // পরবর্তী বাকেটের জন্য prev_max আপডেট
            prev_max = bucket_max[i];
        }
        
        return max_gap;
    }
};

int main() {
    vector<int> nums = {3, 6, 9, 1};
    
    Solution sol;
    cout << "Maximum Gap: " << sol.maximumGap(nums) << endl; 
    // Output: 3 (Sorted: 1, 3, 6, 9. Gaps: 2, 3, 3. Max is 3)
    
    return 0;
}

























/*
 * Problem: 164. Maximum Gap (LeetCode Hard) - **FAANG Bucket Sort Logic**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি আনসর্টেড অ্যারে দেওয়া আছে। 
 * একে সর্ট করার পর, যেকোনো দুটি পাশাপাশি (adjacent) উপাদানের মধ্যে সর্বোচ্চ পার্থক্য (Maximum Gap) কত হবে?
 * শর্ত: Linear time O(N) এবং Linear space O(N) এ করতে হবে! (তাই `std::sort` O(N log N) ব্যবহার করা যাবে না)।
 * 
 * Optimal Approach (Pigeonhole Principle / Bucket Sort):
 * ১. প্রথমে অ্যারের `min` এবং `max` বের করব।
 * ২. যদি $N$ টি উপাদান থাকে, তবে তাদের মধ্যে $N-1$ টি গ্যাপ আছে।
 * ৩. তাহলে "গড় গ্যাপ" (average gap) বা বাকেট সাইজ হবে: `bucket_size = max(1, (max - min) / (n - 1))`।
 *    (Pigeonhole Principle অনুযায়ী, ম্যাক্সিমাম গ্যাপ অবশ্যই এই `bucket_size` এর সমান বা বেশি হবে। 
 *    তাই একই বাকেটের ভেতরের উপাদানগুলোর মধ্যে ম্যাক্স গ্যাপ থাকতে পারে না!)
 * ৪. আমরা `n` টি বাকেট বানাব। প্রতিটি বাকেট শুধু তার ভেতরের `min` এবং `max` মান সেভ করে রাখবে।
 * ৫. অ্যারের প্রতিটি উপাদানকে তার নির্দিষ্ট বাকেটে ফেলব: 
 *    `bucket_idx = (num - min) / bucket_size`।
 *    এবং ওই বাকেটের `min_val` এবং `max_val` আপডেট করব।
 * ৬. সবশেষে, আমরা পাশাপাশি বাকেটগুলোর মধ্যে পার্থক্য বের করব। 
 *    (পূর্ববর্তী বাকেটের `max` এবং বর্তমান বাকেটের `min` এর পার্থক্য)। 
 *    খালি বাকেটগুলো স্কিপ করব।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(N) - বাকেটের জন্য।
 */