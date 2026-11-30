#include <iostream>
#include <vector>

using namespace std;


class Solution {
public:
    int pivotIndex(vector<int>& nums) {
        int totalSum = 0;
        int leftSum = 0;
        
        // Step 1: অ্যারের সব সংখ্যার মোট যোগফল বের করছি
        for (int num : nums) {
            totalSum += num;
        }
        
        // Step 2: অ্যারে ট্রাভার্স করে Pivot Index খুঁজছি
        for (int i = 0; i < nums.size(); i++) {
            // ডান দিকের যোগফল হিসাব করছি
            int rightSum = totalSum - leftSum - nums[i];
            
            // যদি বাম এবং ডান দিকের যোগফল সমান হয়
            if (leftSum == rightSum) {
                return i; // এটিই আমাদের Pivot Index
            }
            
            // পরবর্তী ইনডেক্সের জন্য leftSum আপডেট করছি
            leftSum += nums[i];
        }
        
        return -1; // কোনো Pivot Index পাওয়া যায়নি
    }
};

int main() {
    Solution sol;
    vector<int> nums = {1, 7, 3, 6, 5, 6};
    
    int pivot = sol.pivotIndex(nums);
    cout << "Pivot Index: " << pivot << endl; // Output: 3 (Left Sum: 1+7+3 = 11, Right Sum: 5+6 = 11)
    
    return 0;
}






















/*
 * Problem: 724. Find Pivot Index (LeetCode Easy)
 * 
 * Approach & Intuition:
 * আমাদের এমন একটি ইনডেক্স (Pivot Index) বের করতে হবে যার বাম দিকের সব সংখ্যার যোগফল এবং ডান দিকের সব সংখ্যার যোগফল সমান।
 * যদি এমন কোনো ইনডেক্স না থাকে, তবে -1 রিটার্ন করতে হবে।
 * 
 * Optimal Approach (Prefix Sum):
 * প্রথমে আমরা অ্যারের সব সংখ্যার মোট যোগফল (totalSum) বের করব।
 * এরপর আমরা একটি ভেরিয়েবল (leftSum) রাখব যার প্রাথমিক মান 0।
 * আমরা বাম থেকে ডান দিকে অ্যারে ট্রাভার্স করব।
 * যেকোনো ইনডেক্সে, ডান দিকের যোগফল (rightSum) হবে = totalSum - leftSum - বর্তমান সংখ্যা।
 * যদি leftSum == rightSum হয়, তবে বর্তমান ইনডেক্সটিই হলো Pivot Index।
 * যদি না হয়, তবে leftSum এর সাথে বর্তমান সংখ্যাটি যোগ করে সামনের দিকে এগোব।
 * 
 * Time Complexity: O(n) - দুবার ট্রাভার্স করছি।
 * Space Complexity: O(1) - কোনো অতিরিক্ত স্পেস নেই।
 */