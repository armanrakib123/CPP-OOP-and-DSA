#include <iostream>
#include <vector>

using namespace std;


class Solution {
public:
    vector<int> sortArrayByParity(vector<int>& nums) {
        int left = 0;
        int right = nums.size() - 1;
        
        while (left < right) {
            // যদি left এ জোড় থাকে, তবে ঠিক আছে, ডানে যাও
            if (nums[left] % 2 == 0) {
                left++;
            } 
            // যদি right এ বিজোড় থাকে, তবে ঠিক আছে, বামে যাও
            else if (nums[right] % 2 != 0) {
                right--;
            } 
            // left এ বিজোড় এবং right এ জোড় থাকলে, সোয়াপ করো
            else {
                swap(nums[left], nums[right]);
                left++;
                right--;
            }
        }
        
        return nums;
    }
};

int main() {
    vector<int> nums = {3, 1, 2, 4};
    
    Solution sol;
    vector<int> res = sol.sortArrayByParity(nums);
    
    cout << "Sorted By Parity: ";
    for (int num : res) cout << num << " ";
    cout << endl;
    // Output: 4 2 1 3 (অথবা অন্য যেকোনো ভ্যালিড কম্বিনেশন, যেমন 2 4 3 1)
    
    return 0;
}


























/*
 * Problem: 905. Sort Array By Parity (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি ইন্টিজার অ্যারে দেওয়া আছে। 
 * এর জোড় (even) সংখ্যাগুলোকে অ্যারের শুরুতে এবং বিজোড় (odd) সংখ্যাগুলোকে শেষে রাখতে হবে (in-place)।
 * সিরিয়াল (order) মেটার করে না।
 * 
 * Optimal Approach (Two Pointers):
 * এটি QuickSort এর পার্টিশন লজিকের মতো।
 * ১. দুটি পয়েন্টার নেব: `left = 0` (শুরু থেকে) এবং `right = n - 1` (শেষ থেকে)।
 * ২. `left` পয়েন্টার জোড় সংখ্যা খুঁজবে। যদি এটি জোড় পায়, তবে তা সঠিক জায়গায় আছে, তাই `left++`।
 * ৩. `right` পয়েন্টার বিজোড় সংখ্যা খুঁজবে। যদি এটি বিজোড় পায়, তবে তা সঠিক জায়গায় আছে, তাই `right--`।
 * ৪. যদি `left` এ একটি বিজোড় এবং `right` এ একটি জোড় পাওয়া যায়, তবে তাদের মধ্যে সোয়াপ (swap) করব।
 * 
 * Time Complexity: O(N) (One pass)
 * Space Complexity: O(1)
 */