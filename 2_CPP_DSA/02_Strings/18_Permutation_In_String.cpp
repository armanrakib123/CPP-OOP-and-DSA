#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Solution {
public:
    bool checkInclusion(string s1, string s2) {
        if (s1.length() > s2.length()) return false;
        
        vector<int> s1Count(26, 0);
        vector<int> s2Count(26, 0);
        
        for (int i = 0; i < s1.length(); i++) {
            s1Count[s1[i] - 'a']++;
            s2Count[s2[i] - 'a']++;
        }
        
        if (s1Count == s2Count) return true;
        
        for (int i = s1.length(); i < s2.length(); i++) {
            s2Count[s2[i] - 'a']++;
            s2Count[s2[i - s1.length()] - 'a']--;
            
            if (s1Count == s2Count) return true;
        }
        
        return false;
    }
};

int main() {
    Solution sol;
    cout << "Permutation ('ab', 'eidbaooo'): " << (sol.checkInclusion("ab", "eidbaooo") ? "True" : "False") << endl; // Output: True
    return 0;
}

























/*
 * Problem: 567. Permutation in String (LeetCode Medium)
 * 
 * Approach & Intuition:
 * দুটি স্ট্রিং s1 এবং s2 দেওয়া আছে। চেক করতে হবে s2 এর মধ্যে s1 এর কোনো Permutation (এলোমেলো রূপ) আছে কি না।
 * এটি হুবহু "438. Find All Anagrams" এর মতোই সমস্যা, শুধু এখানে লিস্টের বদলে true/false রিটার্ন করতে হবে।
 * 
 * Optimal Approach (Sliding Window + Frequency Array):
 * s1 এর সাইজের উইন্ডো s2 এর উপর চালাব। দুটি ফ্রিকোয়েন্সি অ্যারে সমান হলে true.
 * 
 * Time Complexity: O(n) - s2 এর দৈর্ঘ্য।
 * Space Complexity: O(1) - ২৬ সাইজের অ্যারে।
 */