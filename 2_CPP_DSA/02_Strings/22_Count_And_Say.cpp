#include <iostream>
#include <string>

using namespace std;

class Solution {
public:
    string countAndSay(int n) {
        if (n == 1) return "1";
        
        string current = "1";
        
        for (int i = 2; i <= n; i++) {
            string nextStr = "";
            int count = 1;
            
            for (int j = 1; j < current.length(); j++) {
                if (current[j] == current[j - 1]) {
                    count++;
                } else {
                    nextStr += to_string(count) + current[j - 1];
                    count = 1; // নতুন ক্যারেক্টারের জন্য কাউন্ট 1
                }
            }
            // লুপ শেষের পর শেষ ক্যারেক্টারগুলো যোগ করা
            nextStr += to_string(count) + current.back();
            current = nextStr; // বর্তমানকে আপডেট করা
        }
        
        return current;
    }
};

int main() {
    Solution sol;
    cout << "Count and Say 4: " << sol.countAndSay(4) << endl; // Output: "1211"
    return 0;
}





























/*
 * Problem: 38. Count and Say (LeetCode Medium)
 * 
 * Approach & Intuition:
 * একটি সিকোয়েন্স তৈরি করতে হবে যেখানে 1 হলো "1"।
 * 2 হবে 1 এর "count and say" -> "একটি 1" -> "11"।
 * 3 হবে 2 এর "count and say" -> "দুটি 1" -> "21"।
 * 4 হবে 3 এর "count and say" -> "একটি 2, একটি 1" -> "1211"।
 * 
 * Optimal Approach (Iterative Construction):
 * আমরা প্রথম সিকোয়েন্স "1" থেকে শুরু করব।
 * এরপর n-1 বার লুপ চালিয়ে পরবর্তী সিকোয়েন্স তৈরি করব।
 * বর্তমান সিকোয়েন্স পড়ার সময় একই ক্যারেক্টার কয়বার আছে তা গুণব এবং নতুন স্ট্রিংয়ে (count + character) যোগ করব।
 * 
 * Time Complexity: O(M), যেখানে M হলো আউটপুট স্ট্রিংয়ের মোট দৈর্ঘ্য।
 * Space Complexity: O(M)
 */