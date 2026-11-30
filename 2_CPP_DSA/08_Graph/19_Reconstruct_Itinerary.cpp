#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <set>
#include <algorithm>

using namespace std;


class Solution {
private:
    unordered_map<string, multiset<string>> adj;
    vector<string> itinerary;
    
    void dfs(string airport) {
        // যতক্ষণ এই এয়ারপোর্ট থেকে যাওয়ার পথ আছে
        while (!adj[airport].empty()) {
            // Lexicographically ছোট ডেসটিনেশনটি নেওয়া
            string nextAirport = *adj[airport].begin();
            // পথটি (টিকেট) মুছে ফেলা
            adj[airport].erase(adj[airport].begin()); 
            dfs(nextAirport);
        }
        // যখন আর যাওয়ার পথ নেই, তখন লিস্টে অ্যাড করা
        itinerary.push_back(airport);
    }

public:
    vector<string> findItinerary(vector<vector<string>>& tickets) {
        // গ্রাফ তৈরি করা (Multiset নিজে থেকেই Lexicographical সর্ট করে রাখে)
        for (auto& t : tickets) {
            adj[t[0]].insert(t[1]);
        }
        
        // JFK থেকে শুরু
        dfs("JFK");
        
        // রিভার্স করা কারণ আমরা পিছন থেকে (Dead end) এয়ারপোর্টগুলো অ্যাড করেছি
        reverse(itinerary.begin(), itinerary.end());
        return itinerary;
    }
};

int main() {
    vector<vector<string>> tickets = {
        {"MUC", "LHR"}, {"JFK", "MUC"}, {"SFO", "SJC"}, {"LHR", "SFO"}
    };
    
    Solution sol;
    vector<string> res = sol.findItinerary(tickets);
    
    cout << "Itinerary: ";
    for (string s : res) cout << s << " ";
    cout << endl;
    // Output: JFK MUC LHR SFO SJC 
    
    return 0;
}






















/*
 * Problem: 332. Reconstruct Itinerary (LeetCode Hard) - **FAANG Eulerian Path**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু ফ্লাইটের টিকেট দেওয়া আছে `[from, to]`। আমাদের "JFK" এয়ারপোর্ট থেকে যাত্রা শুরু করতে হবে। 
 * প্রতিটি টিকেট ঠিক একবার ব্যবহার করে সম্পূর্ণ যাত্রাপথ (Itinerary) বের করতে হবে।
 * যদি একাধিক যাত্রাপথ সম্ভব হয়, তবে Lexicographical Order (অক্ষরক্রম অনুযায়ী) ছোট পথটি বেছে নিতে হবে।
 * 
 * Optimal Approach (DFS / Eulerian Path - Hierholzer's Algorithm):
 * এটি মূলত একটি গ্রাফে "Eulerian Path" খোঁজার সমস্যা (যেখানে প্রতিটি এজ ঠিক একবার ভিজিট করতে হয়)।
 * ১. প্রথমে একটি Adjacency List তৈরি করব। Lexicographical অর্ডারের জন্য আমরা `priority_queue` বা `multiset` ব্যবহার করব।
 * ২. "JFK" থেকে DFS শুরু করব। 
 * ৩. বর্তমান এয়ারপোর্ট থেকে বের হওয়া প্রতিটি ফ্লাইটে যাব এবং সেই ফ্লাইটটি (edge) মুছে দেব।
 * ৪. যখন কোনো এয়ারপোর্ট থেকে আর কোনো ফ্লাইট বাকি থাকবে না (Dead End), তখন আমরা সেই এয়ারপোর্টটিকে আমাদের রেজাল্ট লিস্টে অ্যাড করব।
 * ৫. পুরো DFS শেষ হলে, আমাদের রেজাল্ট লিস্টটি উল্টো অবস্থায় (reverse order) থাকবে। তাই সেটিকে রিভার্স করে রিটার্ন করব।
 * 
 * Time Complexity: O(E log E) - E হলো টিকেটের সংখ্যা। Multiset/Priority Queue তে সাজানোর জন্য।
 * Space Complexity: O(V + E)
 */