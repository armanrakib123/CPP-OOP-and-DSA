#include <iostream>
#include <vector>

using namespace std;


class Solution {
public:
    int climbStairs(int n) {
        // Base cases
        if (n <= 2) return n;
        
        int prev2 = 1; // n-2 (১ম সিঁড়ির জন্য)
        int prev1 = 2; // n-1 (২য় সিঁড়ির জন্য)
        
        int currentWays = 0;
        
        // ৩য় সিঁড়ি থেকে n-তম সিঁড়ি পর্যন্ত
        for (int i = 3; i <= n; i++) {
            currentWays = prev1 + prev2; // f(n) = f(n-1) + f(n-2)
            prev2 = prev1;               // Shift the window
            prev1 = currentWays;
        }
        
        return currentWays;
    }
};

int main() {
    Solution sol;
    int n = 5;
    cout << "Ways to climb " << n << " stairs: " << sol.climbStairs(n) << endl; 
    // Output: 8 (Ways for 1 to 5: 1, 2, 3, 5, 8)
    
    return 0;
}























/*
 * Problem: 70. Climbing Stairs (LeetCode Easy) - **FAANG DP Introduction**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আপনার সামনে n টি সিঁড়ি আছে। প্রতি ধাপে আপনি ১টি বা ২টি সিঁড়ি ডিঙাতে পারেন। 
 * n-তম সিঁড়িতে পৌঁছানোর মোট কতগুলো ভিন্ন উপায় (ways) আছে?
 * 
 * এটি ফিবোনাচ্চি (Fibonacci) সিরিজের একটি ক্লাসিক উদাহরণ।
 * n-তম সিঁড়িতে পৌঁছানোর উপায় = (n-1)-তম সিঁড়িতে পৌঁছানোর উপায় + (n-2)-তম সিঁড়িতে পৌঁছানোর উপায়।
 * কারণ, আপনি (n-1) থেকে ১ ধাপ দিয়ে, অথবা (n-2) থেকে ২ ধাপ দিয়ে n-তম সিঁড়িতে আসতে পারেন।
 * 
 * Optimal Approach (Space Optimized DP):
 * আমরা একটি 1D অ্যারে (`dp`) ব্যবহার করে সমাধান করতে পারি, যার মেমরি O(n)।
 * কিন্তু যেহেতু আমাদের শুধু পূর্ববর্তী ২টি মানেরই (n-1 এবং n-2) প্রয়োজন, তাই আমরা অ্যারের বদলে 
 * দুটি ভ্যারিয়েবল (`prev1`, `prev2`) ব্যবহার করে Space Complexity O(1) এ নামিয়ে আনতে পারি।
 * 
 * Time Complexity: O(n) - একবার ১ থেকে n পর্যন্ত লুপ চালানো।
 * Space Complexity: O(1) - শুধুমাত্র ২টি ভ্যারিয়েবল ব্যবহার করা হয়েছে।
 */