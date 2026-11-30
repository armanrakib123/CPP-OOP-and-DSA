#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <algorithm>

using namespace std;


class Solution {
public:
    string alienOrder(vector<string>& words) {
        unordered_map<char, unordered_set<char>> adj;
        unordered_map<char, int> inDegree;
        
        // প্রথমে সবগুলো ইউনিক অক্ষরকে ম্যাপে ঢোকানো (In-degree 0 দিয়ে)
        for (string& w : words) {
            for (char c : w) {
                inDegree[c] = 0;
            }
        }
        
        // সম্পর্ক (এজ) তৈরি করা
        for (int i = 0; i < words.size() - 1; i++) {
            string w1 = words[i];
            string w2 = words[i + 1];
            
            // প্রিফিক্স রুল ভায়োলেশন চেক (যেমন "abc" এর পরে "ab")
            if (w1.length() > w2.length() && w1.substr(0, w2.length()) == w2) {
                return "";
            }
            
            // প্রথম অমিল (mismatch) অক্ষরটি খোঁজা
            for (int j = 0; j < min(w1.length(), w2.length()); j++) {
                if (w1[j] != w2[j]) {
                    // যদি আগে এজটি না থাকে
                    if (adj[w1[j]].find(w2[j]) == adj[w1[j]].end()) {
                        adj[w1[j]].insert(w2[j]);
                        inDegree[w2[j]]++;
                    }
                    break; // প্রথম অমিল পাওয়ার পর আর চেক করার দরকার নেই
                }
            }
        }
        
        // Topological Sort (Kahn's Algorithm)
        queue<char> q;
        for (auto& entry : inDegree) {
            if (entry.second == 0) {
                q.push(entry.first);
            }
        }
        
        string result = "";
        while (!q.empty()) {
            char curr = q.front();
            q.pop();
            result += curr;
            
            for (char neighbor : adj[curr]) {
                inDegree[neighbor]--;
                if (inDegree[neighbor] == 0) {
                    q.push(neighbor);
                }
            }
        }
        
        // যদি সবগুলো অক্ষর সর্ট করা না যায় (সাইকেল থাকলে)
        if (result.length() != inDegree.size()) {
            return "";
        }
        
        return result;
    }
};

int main() {
    vector<string> words = {"wrt", "wrf", "er", "ett", "rftt"};
    
    Solution sol;
    cout << "Alien Dictionary Order: " << sol.alienOrder(words) << endl; 
    // Output: "wertf"
    
    return 0;
}
























/*
 * Problem: 269. Alien Dictionary (LeetCode Hard / Premium) - **FAANG Most Famous Topological Sort**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * ভিনগ্রহীদের (Alien) একটি ভাষার ডিকশনারি দেওয়া আছে যেখানে শব্দগুলো তাদের অ্যালফাবেট (A-Z) অনুযায়ী সর্ট করা।
 * কিন্তু তাদের অ্যালফাবেটের ক্রম (order) আমাদের চেনা A-Z এর মতো নয়। 
 * আমাদের ওই শব্দগুলো বিশ্লেষণ করে তাদের অ্যালফাবেটের সঠিক ক্রম (Alphabet Order) বের করতে হবে। 
 * যদি কোনো ভ্যালিড অর্ডার না থাকে, তবে "" (Empty String) রিটার্ন করতে হবে।
 * 
 * Optimal Approach (Kahn's Topological Sort):
 * ১. প্রথমে শব্দগুলো থেকে আমরা সম্পর্ক (edges) বের করব। 
 *    যেমন: "wrt" এবং "wrf" এর তুলনা করলে বোঝা যায় 't' এর পরে 'f' আসবে। অর্থাৎ `t -> f` একটি এজ।
 * ২. আমরা একটি Directed Graph তৈরি করব এবং প্রতিটি অক্ষরের In-degree হিসাব করব।
 * ৩. এরপর Kahn's Algorithm (BFS) চালিয়ে Topological Sort বের করব। 
 * ৪. স্পেশাল কেস: "abc" এর পর যদি "ab" থাকে, এটি অসম্ভব (কারন প্রিফিক্স সবসময় আগে বসে)। এক্ষেত্রে "" রিটার্ন করব।
 * ৫. সবশেষে যদি আমরা সবগুলো ইউনিক অক্ষর সর্ট করতে পারি, তবে স্ট্রিং রিটার্ন করব, নয়তো সাইকেল আছে (অসম্ভব)।
 * 
 * Time Complexity: O(C) - যেখানে C হলো ডিকশনারির সবগুলো অক্ষরের মোট দৈর্ঘ্য।
 * Space Complexity: O(1) - কারণ সর্বোচ্চ ২৬টি অক্ষর (A-Z) থাকতে পারে গ্রাফে।
 */