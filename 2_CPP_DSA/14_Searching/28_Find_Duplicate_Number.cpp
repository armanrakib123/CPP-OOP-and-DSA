#include <iostream>
#include <vector>

using namespace std;


class Solution {
public:
    int findDuplicate(vector<int>& nums) {
        int left = 1;
        int right = nums.size() - 1; 
        
        while (left < right) {
            int mid = left + (right - left) / 2;
            int count = 0;
            
            for (int num : nums) {
                if (num <= mid) {
                    count++;
                }
            }
            
            if (count > mid) {
                right = mid;
            } else {
                left = mid + 1;
            }
        }
        
        return left;
    }
    
    
    // Floyd's Cycle Detection Approach O(N)
    int findDuplicateOptimal(vector<int>& nums) {
        int slow = nums[0];
        int fast = nums[nums[0]];
        
        while (slow != fast) {
            slow = nums[slow];
            fast = nums[nums[fast]];
        }
        
        fast = 0;
        while (slow != fast) {
            slow = nums[slow];
            fast = nums[fast];
        }
        return slow;
    }
    
};

int main() {
    vector<int> nums = {1, 3, 4, 2, 2};
    
    Solution sol;
    cout << "Duplicate Number: " << sol.findDuplicate(nums) << endl; 
    cout << "Duplicate Number (Optimal): " << sol.findDuplicateOptimal(nums) << endl;
    // Output: 2
    
    return 0;
}























/*
 * Problem: 287. Find the Duplicate Number (LeetCode Medium) - **FAANG Fast & Slow Pointers / Binary Search**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * `n + 1` সাইজের একটি অ্যারে দেওয়া আছে যেখানে সংখ্যাগুলো `1` থেকে `n` এর মধ্যে।
 * Pigeonhole Principle অনুযায়ী, যেহেতু n খোপে n+1 টি কবুতর আছে, অন্তত একটি কবুতর (সংখ্যা) ডুপ্লিকেট হবেই।
 * শর্ত: অ্যারেকে মডিফাই করা যাবে না (অর্থাৎ সর্ট করা যাবে না) এবং O(1) এক্সট্রা স্পেস ব্যবহার করতে হবে।
 * 
 * Optimal Approach 1: Binary Search on Range [1, n]:
 * ১. আমরা জানি উত্তরটি 1 থেকে n এর মধ্যে হবে।
 * ২. `mid` বের করব। এরপর পুরো অ্যারে স্ক্যান করে গুনব কতগুলো সংখ্যা `mid` এর সমান বা ছোট (`count <= mid`)।
 * ৩. যদি `count > mid` হয়, তার মানে ডুপ্লিকেট সংখ্যাটি `[1, mid]` রেঞ্জের মধ্যেই কোথাও আছে! 
 *    (উদাহরণ: 1 থেকে 3 এর মধ্যে যদি 4 টি সংখ্যা থাকে, তবে ডুপ্লিকেট এখানেই আছে)। তাই `right = mid`।
 * ৪. অন্যথায় ডুপ্লিকেটটি বড় অংশে আছে, `left = mid + 1`।
 * - Time: O(N log N), Space: O(1)।
 * 
 * Optimal Approach 2: Floyd's Tortoise and Hare (Cycle Detection):
 * এটি O(N) সময়ের সলিউশন। অ্যারেকে একটি Linked List হিসেবে চিন্তা করলে ডুপ্লিকেট মানটি একটি Cycle তৈরি করে।
 * আমরা Slow এবং Fast পয়েন্টার দিয়ে সাইকেলের শুরুর পয়েন্ট বের করব।
 */