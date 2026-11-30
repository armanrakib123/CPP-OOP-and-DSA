#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>

using namespace std;


class Solution {
public:
    int trap(vector<int>& height) {
        int n = height.size();
        stack<int> st; // ইনডেক্স রাখার জন্য
        int totalWater = 0;
        
        for (int i = 0; i < n; i++) {
            // যদি বর্তমান ব্লক স্ট্যাকের টপের চেয়ে বড় হয় (মানে গর্ত তৈরি হয়েছে)
            while (!st.empty() && height[i] > height[st.top()]) {
                int bottom = st.top(); // গর্তের সবচেয়ে নিচু জায়গা
                st.pop();
                
                // যদি বামদিকে আর কোনো উঁচু ব্লক না থাকে, তবে পানি জমবে না
                if (st.empty()) break; 
                
                int leftBoundary = st.top();
                int rightBoundary = i;
                
                // গর্তের প্রস্থ এবং উচ্চতা
                int width = rightBoundary - leftBoundary - 1;
                // পানি জমার উচ্চতা হবে বাম এবং ডানের উঁচু ব্লকের মধ্যে যেটি ছোট, সেটি থেকে গর্তের উচ্চতা বাদ দিয়ে
                int boundedHeight = min(height[leftBoundary], height[rightBoundary]) - height[bottom];
                
                totalWater += (width * boundedHeight);
            }
            
            st.push(i);
        }
        
        return totalWater;
    }
};

// টেস্টিং ফাংশন
int main() {
    Solution sol;
    vector<int> height = {0,1,0,2,1,0,1,3,2,1,2,1};
    cout << "Trapped Water: " << sol.trap(height) << endl; // Output: 6
    return 0;
}


























/*
 * Problem: 42. Trapping Rain Water (LeetCode Hard) - **FAANG Super Favorite**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * বিভিন্ন উচ্চতার কিছু ব্লক দেওয়া আছে। বৃষ্টির পর এই ব্লকগুলোর মাঝে মোট কতটুকু পানি জমতে পারবে তা বের করতে হবে।
 * পানি জমার শর্ত হলো, একটি ব্লকের ডানে এবং বামে অবশ্যই তার চেয়ে উঁচু ব্লক থাকতে হবে (গর্ত হতে হবে)।
 * 
 * Optimal Approach 1 (Monotonic Stack): O(n) Time, O(n) Space
 * আমরা একটি Decreasing Stack রাখব। 
 * যখন বর্তমান ব্লকের উচ্চতা স্ট্যাকের টপের চেয়ে বেশি হবে, তার মানে আমরা একটি গর্তের ডানদিকের সীমানা পেয়েছি!
 * তখন টপ পপ করে গর্তের গভীরতা এবং প্রস্থ (width) বের করে জমানো পানির হিসাব করব।
 * 
 * Optimal Approach 2 (Two Pointers): O(n) Time, O(1) Space (Best)
 * এই সমস্যাটি Two Pointers দিয়ে O(1) স্পেসে আরও ভালোভাবে করা যায়, 
 * তবে যেহেতু এটি Stack ফোল্ডার, আমি এখানে Stack এর সমাধানটি দেখাচ্ছি।
 * 
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 */