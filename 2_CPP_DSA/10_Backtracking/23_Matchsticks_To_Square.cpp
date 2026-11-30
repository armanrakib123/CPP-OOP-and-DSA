#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;


class Solution {
private:
    bool backtrack(int index, vector<int>& matchsticks, vector<int>& sides, int target) {
        if (index == matchsticks.size()) {
            return sides[0] == target && sides[1] == target && sides[2] == target && sides[3] == target;
        }
        
        for (int i = 0; i < 4; i++) {
            // Pruning 1: যদি কাঠি বসালে সাইড বড় হয়ে যায়
            if (sides[i] + matchsticks[index] > target) continue;
            
            // Pruning 2: Symmetry Breaking (যদি আগের সাইড আর এই সাইড একই হয়, তবে একই কাজ বারবার করার দরকার নেই)
            if (i > 0 && sides[i] == sides[i - 1]) continue;
            
            sides[i] += matchsticks[index];
            
            if (backtrack(index + 1, matchsticks, sides, target)) {
                return true;
            }
            
            sides[i] -= matchsticks[index]; // Backtrack
        }
        
        return false;
    }

public:
    bool makesquare(vector<int>& matchsticks) {
        if (matchsticks.size() < 4) return false;
        
        int sum = accumulate(matchsticks.begin(), matchsticks.end(), 0);
        if (sum % 4 != 0) return false;
        
        int target = sum / 4;
        
        // বড় কাঠিগুলো আগে বসালে Pruning ভালো হয়
        sort(matchsticks.rbegin(), matchsticks.rend());
        
        vector<int> sides(4, 0);
        return backtrack(0, matchsticks, sides, target);
    }
};

int main() {
    vector<int> matchsticks = {1, 1, 2, 2, 2};
    
    Solution sol;
    cout << "Can make square? " << (sol.makesquare(matchsticks) ? "Yes" : "No") << endl; 
    // Output: Yes (1+1, 2, 2, 2)
    
    return 0;
}



























/*
 * Problem: 473. Matchsticks to Square (LeetCode Medium) - **FAANG Partition Problem**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু দিয়াশলাই কাঠি (matchsticks) দেওয়া আছে। সবগুলো কাঠি ব্যবহার করে কি একটি নিখুঁত বর্গক্ষেত্র (Square) বানানো সম্ভব?
 * কাঠি ভাঙা যাবে না, শুধু জোড়া লাগানো যাবে।
 * 
 * Optimal Approach (Backtracking with Pruning):
 * এটি "Fair Distribution of Cookies" বা "Partition into K equal subsets" (k=4) এর মতো।
 * ১. প্রথমে সব কাঠির দৈর্ঘ্যের যোগফল বের করব। যদি যোগফল ৪ দিয়ে ভাগ করা না যায়, তবে স্কয়ার বানানো অসম্ভব (False)।
 * ২. টার্গেট দৈর্ঘ্য হবে `target = sum / 4`।
 * ৩. ৪টি সাইড ট্র্যাকিংয়ের জন্য `sides` অ্যারে (সাইজ 4) নেব।
 * ৪. প্রতিটি কাঠিকে ৪টি সাইডের যেকোনো একটিতে বসানোর চেষ্টা করব (Backtracking)।
 * 
 * Pruning (খুবই গুরুত্বপূর্ণ):
 * - কাঠিগুলো ডিসেন্ডিং (Descending) অর্ডারে সর্ট করব। বড় কাঠিগুলো আগে বসালে দ্রুত ভুল পথ ধরা পড়ে (Fail fast)।
 * - যদি `sides[i] + stick > target` হয়, তবে ওই সাইডে বসাব না।
 * - যদি `sides[i] == sides[i-1]` হয় (অর্থাৎ আগের সাইড এবং বর্তমান সাইডের দৈর্ঘ্য একই), তবে স্কিপ করব (Symmetry Breaking)।
 * 
 * Time Complexity: O(4^N) - Pruning এর কারণে অনেক ফাস্ট।
 * Space Complexity: O(N)
 */