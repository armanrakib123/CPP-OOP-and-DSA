#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
    void sortColors(vector<int>& nums) {
        int low = 0;
        int mid = 0;
        int high = nums.size() - 1;
        
        while (mid <= high) {
            if (nums[mid] == 0) {
                swap(nums[low], nums[mid]);
                low++;
                mid++;
            } 
            else if (nums[mid] == 1) {
                mid++;
            } 
            else if (nums[mid] == 2) {
                swap(nums[mid], nums[high]);
                high--;
            }
        }
    }
};

int main() {
    vector<int> nums = {2, 0, 2, 1, 1, 0};
    
    Solution sol;
    sol.sortColors(nums);
    
    cout << "Sorted Colors: ";
    for (int num : nums) cout << num << " ";
    cout << endl;
    // Output: 0 0 1 1 2 2
    
    return 0;
}






















/*
 * Problem: 75. Sort Colors (LeetCode Medium) - **FAANG Dutch National Flag Algorithm**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি অ্যারে দেওয়া আছে যেখানে শুধুমাত্র 0 (লাল), 1 (সাদা) এবং 2 (নীল) আছে।
 * অ্যারেকে ইন-প্লেস (in-place) সর্ট করতে হবে (অর্থাৎ 0 গুলো আগে, তারপর 1, তারপর 2)।
 * শর্ত: লাইব্রেরি সর্ট ফাংশন ব্যবহার করা যাবে না এবং O(1) স্পেসে করতে হবে (Single pass)।
 * 
 * Optimal Approach (Dutch National Flag Algorithm - Three Pointers):
 * ৩টি পয়েন্টার নেব: `low`, `mid`, `high`।
 * ১. `low = 0`, `mid = 0`, `high = n - 1`।
 * ২. `mid` পয়েন্টার দিয়ে লুপ চালাব যতক্ষণ না `mid <= high`:
 *    - যদি `arr[mid] == 0` হয়: আমরা জানি 0 গুলো শুরুতে থাকবে। 
 *      তাই `arr[low]` এবং `arr[mid]` সোয়াপ করব। এরপর `low++` এবং `mid++`।
 *    - যদি `arr[mid] == 1` হয়: 1 গুলো মাঝখানেই থাকবে। 
 *      তাই কিছুই সোয়াপ করব না, শুধু `mid++` করব।
 *    - যদি `arr[mid] == 2` হয়: আমরা জানি 2 গুলো শেষে থাকবে। 
 *      তাই `arr[mid]` এবং `arr[high]` সোয়াপ করব। এরপর `high--`। 
 *      (লক্ষ্যণীয়: এখানে `mid++` করব না, কারণ `high` থেকে যে নতুন উপাদানটি `mid` এ এসেছে, সেটি 0 বা 1 হতে পারে, যা পুনরায় চেক করা দরকার)।
 * 
 * Time Complexity: O(N) (One pass)
 * Space Complexity: O(1)
 */