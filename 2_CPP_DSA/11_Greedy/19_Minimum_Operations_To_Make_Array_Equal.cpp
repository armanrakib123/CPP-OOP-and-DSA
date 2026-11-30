#include <iostream>

using namespace std;


class Solution {
public:
    int minOperations(int n) {
        int operations = 0;
        int target = n; // মিডিয়ান
        
        // শুধু প্রথমার্ধের জন্য লুপ
        for (int i = 0; i < n / 2; i++) {
            int current_val = (2 * i) + 1;
            operations += (target - current_val);
        }
        
        return operations;
        
        // O(1) Math Approach: return (n * n) / 4;
    }
};

int main() {
    int n = 3;
    Solution sol;
    cout << "Min Operations for n=3: " << sol.minOperations(n) << endl; 
    // Output: 2 ([1,3,5] -> [2,3,4] -> [3,3,3])
    
    int n2 = 6;
    cout << "Min Operations for n=6: " << sol.minOperations(n2) << endl;
    // Output: 9
    
    return 0;
}





















/*
 * Problem: 1551. Minimum Operations to Make Array Equal (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি অ্যারে দেওয়া আছে যার উপাদানগুলো হলো `arr[i] = (2 * i) + 1` (অর্থাৎ 1, 3, 5, 7... বিজোড় সংখ্যাগুলো)।
 * আপনি যেকোনো ধাপে একটি উপাদান থেকে ১ বিয়োগ এবং অন্য উপাদান থেকে ১ যোগ করতে পারবেন। 
 * সবগুলো উপাদানকে সমান করতে সর্বনিম্ন কয়টি অপারেশন লাগবে?
 * 
 * Optimal Approach (Greedy / Math):
 * ১. যেহেতু আমরা একটি থেকে কমাচ্ছি এবং অন্যটিতে বাড়াচ্ছি, তাই অ্যারের গড় (Average) বা মিডিয়ান (Median) মানটি অপরিবর্তিত থাকবে।
 * ২. সবগুলো মানকে সমান করতে হলে, সবাইকে অ্যারের মিডিয়ান মানের সমান বানাতে হবে। 
 * ৩. n-সাইজের এই অ্যারের মিডিয়ান হলো `n` নিজেই।
 *    যেমন: n=3 হলে অ্যারে [1, 3, 5]। মিডিয়ান = 3।
 *    n=4 হলে অ্যারে [1, 3, 5, 7]। মিডিয়ান = 4।
 * ৪. আমরা শুধু অ্যারের প্রথমার্ধের (first half) উপাদানগুলোকে মিডিয়ানে পৌঁছাতে কয়টি অপারেশন লাগে তা যোগ করব।
 *    কারণ প্রথমার্ধের যতগুলো যোগ হবে, দ্বিতীয়ার্ধ থেকে ঠিক ততগুলো বিয়োগ হবে।
 * 
 * Time Complexity: O(N) (বা O(1) ম্যাথমেটিক্যাল ফর্মুলা দিয়ে)।
 * Space Complexity: O(1)
 */