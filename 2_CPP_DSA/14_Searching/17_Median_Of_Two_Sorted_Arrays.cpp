#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;


class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {

        if (nums1.size() > nums2.size()) {
            return findMedianSortedArrays(nums2, nums1);
        }
        
        int x = nums1.size();
        int y = nums2.size();
        
        int left = 0;
        int right = x;
        
        while (left <= right) {
            int partitionX = left + (right - left) / 2;
            int partitionY = (x + y + 1) / 2 - partitionX;
    
            int maxLeftX = (partitionX == 0) ? INT_MIN : nums1[partitionX - 1];
            int minRightX = (partitionX == x) ? INT_MAX : nums1[partitionX];
            
            int maxLeftY = (partitionY == 0) ? INT_MIN : nums2[partitionY - 1];
            int minRightY = (partitionY == y) ? INT_MAX : nums2[partitionY];
            
            if (maxLeftX <= minRightY && maxLeftY <= minRightX) {
                if ((x + y) % 2 == 0) {
                    return ((double)max(maxLeftX, maxLeftY) + min(minRightX, minRightY)) / 2;
                } 
                else {
                    return (double)max(maxLeftX, maxLeftY);
                }
            } 
            else if (maxLeftX > minRightY) {
                right = partitionX - 1;
            } 
            else {
                left = partitionX + 1;
            }
        }
        
        return 0.0;
    }
};

int main() {
    vector<int> nums1 = {1, 3};
    vector<int> nums2 = {2};
    
    Solution sol;
    cout << "Median is: " << sol.findMedianSortedArrays(nums1, nums2) << endl; 
    // Output: 2.0
    
    vector<int> nums3 = {1, 2};
    vector<int> nums4 = {3, 4};
    cout << "Median is: " << sol.findMedianSortedArrays(nums3, nums4) << endl; 
    // Output: 2.5
    
    return 0;
}






















/*
 * Problem: 4. Median of Two Sorted Arrays (LeetCode Hard) - **FAANG Most Famous Hard**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * দুটি সর্টেড অ্যারে দেওয়া আছে। তাদের একসাথে মার্জ (merge) করলে যে নতুন অ্যারেটি হবে, তার মিডিয়ান (Median) বের করতে হবে।
 * শর্ত হলো: Time Complexity অবশ্যই O(log(min(M, N))) হতে হবে।
 * 
 * Optimal Approach (Binary Search on Partitions):
 * ১. আমরা ছোট অ্যারের ওপর বাইনারি সার্চ চালাব (যাতে সার্চ স্পেস ছোট হয়)। ধরি A (ছোট) এবং B (বড়)।
 * ২. আমাদের কাজ হলো দুটি অ্যারেকে এমনভাবে ২ ভাগে ভাগ করা (Partition), যেন:
 *    - বাম অংশের মোট উপাদান = ডান অংশের মোট উপাদান (বা ১টি বেশি যদি মোট সাইজ বিজোড় হয়)।
 *    - বাম অংশের সর্বোচ্চ মান (MaxLeft) <= ডান অংশের সর্বনিম্ন মান (MinRight)।
 * 3. আমরা `A` তে একটি পার্টিশন `i` (mid) ধরব। তাহলে `B` তে পার্টিশন হবে `j = (total_length + 1) / 2 - i`।
 * 4. চেক করব: `maxLeftA <= minRightB` এবং `maxLeftB <= minRightA` কিনা।
 * 5. যদি শর্ত মেলে, তবে আমরা সঠিক পার্টিশন পেয়ে গেছি!
 *    - মোট সাইজ বিজোড় হলে: `max(maxLeftA, maxLeftB)`
 *    - মোট সাইজ জোড় হলে: `(max(maxLeftA, maxLeftB) + min(minRightA, minRightB)) / 2.0`
 * 6. যদি `maxLeftA > minRightB` হয়, তার মানে A এর বাম অংশে অনেক বড় উপাদান চলে এসেছে। তাই `right = i - 1` (বামে যাব)।
 * 7. অন্যথায় `left = i + 1` (ডানে যাব)।
 * 
 * Time Complexity: O(log(min(M, N)))
 * Space Complexity: O(1)
 */