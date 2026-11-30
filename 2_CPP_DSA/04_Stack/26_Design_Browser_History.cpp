#include <iostream>
#include <string>
#include <vector>

using namespace std;


class BrowserHistory {
private:
    vector<string> history;
    int curr;

public:
    BrowserHistory(string homepage) {
        history.push_back(homepage);
        curr = 0;
    }
    
    void visit(string url) {
        // সামনের হিস্ট্রি ডিলিট করা (vector resize)
        history.resize(curr + 1);
        
        // নতুন পেজ অ্যাড করা
        history.push_back(url);
        curr++;
    }
    
    string back(int steps) {
        // পেছনের হিস্ট্রিতে যাওয়া
        curr = max(0, curr - steps);
        return history[curr];
    }
    
    string forward(int steps) {
        // সামনের হিস্ট্রিতে যাওয়া
        int lastIndex = history.size() - 1;
        curr = min(lastIndex, curr + steps);
        return history[curr];
    }
};

// টেস্টিং ফাংশন
int main() {
    BrowserHistory* browserHistory = new BrowserHistory("leetcode.com");
    browserHistory->visit("google.com");       // leetcode.com -> [google.com]
    browserHistory->visit("facebook.com");     // leetcode.com -> google.com -> [facebook.com]
    browserHistory->visit("youtube.com");      // leetcode.com -> google.com -> facebook.com -> [youtube.com]
    
    cout << "Back 1: " << browserHistory->back(1) << endl;           // Output: "facebook.com"
    cout << "Back 1: " << browserHistory->back(1) << endl;           // Output: "google.com"
    cout << "Forward 1: " << browserHistory->forward(1) << endl;     // Output: "facebook.com"
    
    browserHistory->visit("linkedin.com");     // leetcode.com -> google.com -> facebook.com -> [linkedin.com] (youtube deleted)
    
    cout << "Forward 2: " << browserHistory->forward(2) << endl;     // Output: "linkedin.com" (cannot go forward)
    cout << "Back 2: " << browserHistory->back(2) << endl;           // Output: "google.com"
    cout << "Back 7: " << browserHistory->back(7) << endl;           // Output: "leetcode.com"
    
    delete browserHistory;
    return 0;
}
























/*
 * Problem: 1472. Design Browser History (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি ব্রাউজারের হিস্ট্রি মেইনটেইন করতে হবে। 
 * - visit(url): নতুন পেজে যাওয়া (এর ফলে সামনের সব forward হিস্ট্রি ডিলিট হয়ে যায়)।
 * - back(steps): পেছনের হিস্ট্রিতে যাওয়া।
 * - forward(steps): সামনের হিস্ট্রিতে যাওয়া।
 * 
 * Optimal Approach (Using Vector/Stack logic):
 * দুটি Stack (backStack, forwardStack) দিয়ে করা যায়। 
 * তবে একটি Vector এবং একটি `currentIndex` দিয়ে করাটা আরও বেশি অপটিমাল এবং সহজ।
 * - Vector এ হিস্ট্রি সেভ থাকবে। `curr` ইনডেক্স ট্র্যাক করবে আমরা এখন কোন পেজে আছি।
 * - visit: `curr` এর পরের সব হিস্ট্রি ডিলিট করে নতুন পেজ অ্যাড করব।
 * - back: `curr` কে steps পরিমাণ পেছাব (তবে 0 এর নিচে নয়)।
 * - forward: `curr` কে steps পরিমাণ এগোব (তবে শেষ ইনডেক্সের বেশি নয়)।
 * 
 * Time Complexity: visit: O(1) Amortized, back/forward: O(1)
 * Space Complexity: O(n)
 */