#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <unordered_set>

using namespace std;


class Solution {
public:
    int minMutation(string startGene, string endGene, vector<string>& bank) {
        unordered_set<string> bankSet(bank.begin(), bank.end());
        
        // টার্গেট জিন যদি ব্যাংক এ না থাকে
        if (!bankSet.count(endGene)) return -1;
        
        queue<pair<string, int>> q; // {gene_string, steps}
        unordered_set<string> visited;
        
        q.push({startGene, 0});
        visited.insert(startGene);
        
        vector<char> choices = {'A', 'C', 'G', 'T'};
        
        while (!q.empty()) {
            auto curr = q.front();
            q.pop();
            
            string currGene = curr.first;
            int steps = curr.second;
            
            if (currGene == endGene) {
                return steps;
            }
            
            // ৮টি ক্যারেক্টারের প্রতিটির জন্য মিউটেশন ট্রাই করা
            for (int i = 0; i < 8; i++) {
                char originalChar = currGene[i];
                
                for (char choice : choices) {
                    if (choice == originalChar) continue;
                    
                    currGene[i] = choice; // পরিবর্তন করা হলো
                    
                    // যদি এই মিউটেশনটি ভ্যালিড হয় এবং আগে ভিজিট না হয়ে থাকে
                    if (bankSet.count(currGene) && !visited.count(currGene)) {
                        visited.insert(currGene);
                        q.push({currGene, steps + 1});
                    }
                }
                
                currGene[i] = originalChar; // পূর্বের অবস্থায় ফেরত আনা (Backtrack for string)
            }
        }
        
        return -1;
    }
};

int main() {
    Solution sol;
    vector<string> bank = {"AACCGGTA", "AACCGCTA", "AAACGGTA"};
    cout << "Min Mutation: " << sol.minMutation("AACCGGTT", "AACCGGTA", bank) << endl; // Output: 1
    return 0;
}

























/*
 * Problem: 433. Minimum Genetic Mutation (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি জিন স্ট্রিং `startGene` কে `endGene` এ রূপান্তর করতে সর্বনিম্ন কতটি মিউটেশন (mutation) লাগবে তা বের করতে হবে।
 * প্রতিটি মিউটেশনে জিনের যেকোনো একটি ক্যারেক্টার পরিবর্তন হতে পারে (A, C, G, T)।
 * প্রতিটি অন্তর্বর্তীকালীন জিন স্ট্রিং অবশ্যই প্রদত্ত জিন ব্যাংক (`bank`) এ থাকতে হবে।
 * 
 * Optimal Approach (BFS - Shortest Path):
 * এটি মূলত "Word Ladder" বা "Open the Lock" এর মতোই গ্রাফের শর্টেস্ট পাথ প্রবলেম।
 * আমরা `startGene` থেকে শুরু করে প্রতি ক্যারেক্টার পরিবর্তন করে ৪টি সম্ভাব্য অক্ষরের কম্বিনেশন তৈরি করব।
 * যদি নতুন জিন ব্যাংক এ থাকে এবং আগে ভিজিট না করা হয়, তবে আমরা BFS Queue তে পুশ করব।
 * 
 * Time Complexity: O(N * L * 4) - যেখানে N হলো ব্যাংকের সাইজ, L হলো জিনের লেন্থ (ফিক্সড ৮)।
 * Space Complexity: O(N)
 */