#include <iostream>
#include <vector>
#include <string>
#include <unordered_set>

using namespace std;



class TrieNode {
public:
    TrieNode* children[26];
    string word; // শব্দের শেষে পুরো শব্দটি স্টোর করব
    
    TrieNode() {
        for (int i = 0; i < 26; i++) children[i] = nullptr;
        word = "";
    }
};

class Solution {
private:
    void dfs(vector<vector<char>>& board, int r, int c, TrieNode* node, vector<string>& result) {
        // Boundary and visited check
        if (r < 0 || c < 0 || r >= board.size() || c >= board[0].size() || board[r][c] == '#') {
            return;
        }
        
        char ch = board[r][c];
        TrieNode* nextNode = node->children[ch - 'a'];
        
        // যদি Trie তে এই অক্ষরটি না থাকে
        if (nextNode == nullptr) return;
        
        // যদি একটি সম্পূর্ণ শব্দ পাওয়া যায়
        if (nextNode->word != "") {
            result.push_back(nextNode->word);
            nextNode->word = ""; // ডুপ্লিকেট রোধ করতে শব্দটি মুছে দেওয়া
        }
        
        // Visited mark
        board[r][c] = '#';
        
        // চারদিকে এক্সপ্লোর করা
        dfs(board, r - 1, c, nextNode, result);
        dfs(board, r + 1, c, nextNode, result);
        dfs(board, r, c - 1, nextNode, result);
        dfs(board, r, c + 1, nextNode, result);
        
        // Backtrack
        board[r][c] = ch;
    }

public:
    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        // ১. Trie তৈরি করা
        TrieNode* root = new TrieNode();
        for (string w : words) {
            TrieNode* curr = root;
            for (char c : w) {
                if (curr->children[c - 'a'] == nullptr) {
                    curr->children[c - 'a'] = new TrieNode();
                }
                curr = curr->children[c - 'a'];
            }
            curr->word = w; // লিফ নোডে পুরো শব্দটি রেখে দিচ্ছি
        }
        
        vector<string> result;
        int m = board.size();
        int n = board[0].size();
        
        // ২. গ্রিডের প্রতি সেল থেকে DFS চালানো
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                dfs(board, i, j, root, result);
            }
        }
        
        return result;
    }
};

int main() {
    vector<vector<char>> board = {
        {'o', 'a', 'a', 'n'},
        {'e', 't', 'a', 'e'},
        {'i', 'h', 'k', 'r'},
        {'i', 'f', 'l', 'v'}
    };
    vector<string> words = {"oath", "pea", "eat", "rain"};
    
    Solution sol;
    vector<string> res = sol.findWords(board, words);
    
    cout << "Words Found:\n";
    for (string w : res) cout << w << endl;
    // Output: oath, eat
    
    return 0;
}
























/*
 * Problem: 212. Word Search II (LeetCode Hard) - **FAANG Advanced (Trie + Backtracking)**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * Word Search I এ একটি শব্দ খোঁজা হতো। এখানে অনেকগুলো (words array) শব্দ খুঁজতে হবে। 
 * যদি প্রতিটি শব্দের জন্য আমরা আলাদাভাবে Word Search I চালাই, তবে Time Complexity অনেক বেশি হবে।
 * 
 * Optimal Approach (Trie + DFS/Backtracking):
 * ১. প্রথমে `words` অ্যারের সবগুলো শব্দ নিয়ে একটি **Trie (Prefix Tree)** বানাব। 
 *    এতে করে আমরা একবারে একাধিক শব্দের প্রিফিক্স চেক করতে পারব। 
 * ২. গ্রিডের প্রতিটি সেল থেকে DFS শুরু করব। 
 * ৩. DFS চলাকালীন সময়ে আমরা Trie-এর নোড ধরে এগোব। যদি Trie তে ওই অক্ষরের কোনো চাইল্ড না থাকে, তবে আমরা সাথে সাথে রিটার্ন করব (Pruning)।
 * ৪. যদি কোনো নোডে `isEnd` true পাই (বা শব্দটি স্টোর করা থাকে), তার মানে আমরা একটি শব্দ পেয়েছি।
 * ৫. একই শব্দ বারবার যেন রেজাল্টে না আসে, তাই একবার পাওয়ার পর Trie থেকে শব্দটি মুছে দেব (বা এম্পটি স্ট্রিং করে দেব)।
 * 
 * Time Complexity: O(M * N * 3^L) - L হলো সবচেয়ে বড় শব্দের দৈর্ঘ্য। কিন্তু Trie এর কারণে প্র্যাকটিক্যালি এটি অনেক ফাস্ট।
 * Space Complexity: O(Total letters in words) - Trie এর জন্য।
 */