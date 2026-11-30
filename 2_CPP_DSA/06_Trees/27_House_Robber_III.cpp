#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};


class Solution {
private:
    // returns {robbed, not_robbed}
    pair<int, int> robHelper(TreeNode* root) {
        if (root == nullptr) return {0, 0};
        
        auto left = robHelper(root->left);
        auto right = robHelper(root->right);
        
        // বর্তমান ঘর রোব করলে চাইল্ড রোব করা যাবে না
        int robCurrent = root->val + left.second + right.second;
        
        // বর্তমান ঘর রোব না করলে চাইল্ডদের বেস্ট অপশনগুলোর যোগফল
        int dontRobCurrent = max(left.first, left.second) + max(right.first, right.second);
        
        return {robCurrent, dontRobCurrent};
    }

public:
    int rob(TreeNode* root) {
        auto result = robHelper(root);
        return max(result.first, result.second);
    }
};

int main() {
    TreeNode* root = new TreeNode(3);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->right = new TreeNode(3);
    root->right->right = new TreeNode(1);
    
    Solution sol;
    cout << "Max Rob Value: " << sol.rob(root) << endl; // Output: 7 (3 + 3 + 1)
    return 0;
}




















/*
 * Problem: 337. House Robber III (LeetCode Medium) - **FAANG DP & Trees**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * ট্রির প্রতিটি নোড একটি ঘরকে নির্দেশ করে। চোর কোনো সরাসরি যুক্ত থাকা দুটি ঘরে চুরি করতে পারবে না (অর্থাৎ প্যারেন্ট ও চাইল্ড একসাথে রোব করা যাবে না)।
 * আমাদের সর্বোচ্চ কত টাকা চুরি করা সম্ভব তা বের করতে হবে।
 * 
 * Optimal Approach (Tree Dynamic Programming - Bottom-Up):
 * প্রতিটি নোডে চোরের কাছে দুটি অপশন থাকবে:
 * ১. বর্তমান নোডটি চুরি করা (Rob): 
 *    বর্তমান নোড চুরি করলে তার চাইল্ডগুলোকে চুরি করা যাবে না। 
 *    টাকা = `node->val + left_not_robbed + right_not_robbed`
 * ২. বর্তমান নোডটি চুরি না করা (Don't Rob): 
 *    বর্তমান নোড চুরি না করলে চাইল্ডগুলোকে চুরি করার বা না করার পূর্ণ স্বাধীনতা আছে। 
 *    টাকা = `max(left_robbed, left_not_robbed) + max(right_robbed, right_not_robbed)`
 * 
 * আমরা প্রতিটি নোড থেকে একটি পেয়ার (pair/vector of size 2) রিটার্ন করব: `{robbed_value, not_robbed_value}`।
 * 
 * Time Complexity: O(N) - প্রতিটি নোড একবার প্রসেস করা হয়।
 * Space Complexity: O(H) - রিকার্সন স্ট্যাক।
 */