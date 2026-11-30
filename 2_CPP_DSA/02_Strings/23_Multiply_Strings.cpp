#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    string multiply(string num1, string num2) {
        if (num1 == "0" || num2 == "0") return "0";
        
        int m = num1.size(), n = num2.size();
        vector<int> result(m + n, 0);
        
        // পিছন থেকে গুণ শুরু
        for (int i = m - 1; i >= 0; i--) {
            for (int j = n - 1; j >= 0; j--) {
                int mul = (num1[i] - '0') * (num2[j] - '0');
                
                // আগের যোগফল বা ক্যারি এর সাথে যোগ
                int sum = mul + result[i + j + 1];
                
                // বর্তমান ঘরে বসবে remainder
                result[i + j + 1] = sum % 10;
                // সামনের ঘরে যাবে ক্যারি
                result[i + j] += sum / 10;
            }
        }
        
        string product = "";
        for (int val : result) {
            // শুরুর দিকের 0 গুলো বাদ দেব
            if (!(product.empty() && val == 0)) {
                product += to_string(val);
            }
        }
        
        return product;
    }
};

int main() {
    Solution sol;
    cout << "Multiply '123' and '456': " << sol.multiply("123", "456") << endl; // Output: "56088"
    return 0;
}

























/*
 * Problem: 43. Multiply Strings (LeetCode Medium)
 * 
 * Approach & Intuition:
 * দুটি বড় সংখ্যা স্ট্রিং হিসেবে দেওয়া আছে, তাদের গুণফল স্ট্রিং হিসেবেই রিটার্ন করতে হবে। 
 * কোনো বিল্ট-ইন BigInteger লাইব্রেরি ব্যবহার করা যাবে লালিত হবে না।
 * 
 * Optimal Approach (School Multiplication):
 * আমরা ছোটবেলায় যেভাবে গুণ করতাম, ঠিক সেভাবেই করব। 
 * num1 এর i-তম এবং num2 এর j-তম ডিজিটের গুণফল সবসময় রেজাল্ট অ্যারের [i + j, i + j + 1] পজিশনে প্রভাব ফেলবে।
 * 
 * Time Complexity: O(M * N) - যেখানে M এবং N হলো দুটি স্ট্রিংয়ের দৈর্ঘ্য।
 * Space Complexity: O(M + N) - রেজাল্ট অ্যারে।
 */