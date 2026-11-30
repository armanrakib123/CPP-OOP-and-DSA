#include <iostream>
#include <vector>
#include <string>

using namespace std;


class Solution {
public:
    vector<string> buildArray(vector<int>& target, int n) {
        vector<string> result;
        int targetIndex = 0;
        
        for (int currentNumber = 1; currentNumber <= n; currentNumber++) {
            // যদি টার্গেটের সব এলিমেন্ট পাওয়া হয়ে যায়
            if (targetIndex >= target.size()) {
                break;
            }
            
            if (currentNumber == target[targetIndex]) {
                // টার্গেটে আছে, তাই পুশ করব এবং টার্গেট ইনডেক্স বাড়াব
                result.push_back("Push");
                targetIndex++;
            } else {
                // টার্গেটে নেই, তাই পুশ করে আবার পপ করে দেব
                result.push_back("Push");
                result.push_back("Pop");
            }
        }
        
        return result;
    }
};

// টেস্টিং ফাংশন
int main() {
    Solution sol;
    vector<int> target = {1, 3};
    int n = 3;
    
    vector<string> result = sol.buildArray(target, n);
    cout << "Operations: [ ";
    for (string op : result) {
        cout << op << " ";
    }
    cout << "]" << endl; // Output: [ Push Push Pop Push ]
    
    return 0;
}























/*
 * Problem: 1441. Build an Array With Stack Operations (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি টার্গেট (target) অ্যারে দেওয়া আছে এবং একটি সংখ্যার ধারা 1, 2, 3, ..., n দেওয়া আছে।
 * আমাদের "Push" এবং "Pop" স্ট্রিং ব্যবহার করে ঠিক টার্গেট অ্যারের মতো একটি স্ট্যাক বানাতে হবে।
 * 
 * Optimal Approach:
 * আমরা 1 থেকে শুরু করে সংখ্যাগুলো চেক করব।
 * যদি বর্তমান সংখ্যা টার্গেট অ্যারেতে থাকে, তবে শুধু "Push" করব।
 * যদি টার্গেট অ্যারেতে না থাকে, তার মানে সংখ্যাটি স্ট্যাকে ঢুকে আবার বের হয়ে গেছে, 
 * তাই আমরা "Push" এর পর সাথে সাথে "Pop" করব।
 * যখন টার্গেট অ্যারের সব এলিমেন্ট কভার হয়ে যাবে, তখন আমরা ব্রেক করে দেব।
 * 
 * Time Complexity: O(n)
 * Space Complexity: O(n) - আউটপুট অ্যারের জন্য।
 */