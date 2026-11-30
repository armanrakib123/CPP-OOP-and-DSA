#include <iostream>
#include <vector>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};


class Solution {
private:
    TreeNode* helper(const vector<int>& nums, int left, int right) {
        if (left > right) return nullptr;
        
        int mid = left + (right - left) / 2;
        TreeNode* node = new TreeNode(nums[mid]);
        
        node->left = helper(nums, left, mid - 1);
        node->right = helper(nums, mid + 1, right);
        
        return node;
    }

public:
    TreeNode* sortedArrayToBST(vector<int>& nums) {
        return helper(nums, 0, nums.size() - 1);
    }
};

int main() {
    vector<int> nums = {-10, -3, 0, 5, 9};
    Solution sol;
    TreeNode* root = sol.sortedArrayToBST(nums);
    cout << "Root Val: " << root->val << endl; // Output: 0
    return 0;
}























/*
 * Problem: 108. Convert Sorted Array to Binary Search Tree (LeetCode Easy) - **FAANG Essential**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি আরোহী ক্রমানুসারে সাজানো (sorted in ascending order) অ্যারে দেওয়া আছে। 
 * এটিকে একটি হাইট-ব্যালেন্সড (Height-Balanced) BST তে রূপান্তর করতে হবে।
 * 
 * Optimal Approach (Divide & Conquer):
 * যেহেতু অ্যারেটি সাজানো, তাই অ্যারের ঠিক মাঝের এলিমেন্টটি (middle element) হবে ট্রির রুট নোড।
 * তাহলে রুটের বাম পাশের অংশটি বাম সাব-ট্রি এবং ডান পাশের অংশটি ডান সাব-ট্রি গঠন করবে।
 * ১. মিডল এলিমেন্ট বের করি: `mid = left + (right - left) / 2`
 * ২. `mid` ভ্যালু দিয়ে রুট নোড বানাব।
 * ৩. রিকার্সিভলি বাম পাশের সেগমেন্ট দিয়ে `root->left` এবং ডান পাশের সেগমেন্ট দিয়ে `root->right` বিল্ড করব।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(log N) - ব্যালেন্সড ট্রির উচ্চতা ও রিকার্সন স্ট্যাকের সাইজ হবে log N।
 */