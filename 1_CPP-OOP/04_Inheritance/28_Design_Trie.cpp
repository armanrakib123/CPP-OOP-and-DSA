#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;

// ট্রাই নোড
class TrieNode {
public:
    unordered_map<char, TrieNode*> children;
    bool isWord;
    TrieNode() : isWord(false) {}
    ~TrieNode() {
        for (auto& pair : children) {
            delete pair.second;
        }
    }
};

// ১. Base Class: Basic Exact-Match Trie
class SimpleTrie {
protected:
    TrieNode* root;

public:
    SimpleTrie() {
        root = new TrieNode();
    }

    // শব্দ ইনসার্ট
    void insert(string word) {
        TrieNode* curr = root;
        for (char ch : word) {
            if (!curr->children.count(ch)) {
                curr->children[ch] = new TrieNode();
            }
            curr = curr->children[ch];
        }
        curr->isWord = true;
    }

    // সম্পূর্ণ শব্দ সার্চ (Exact Match)
    bool search(string word) {
        TrieNode* curr = root;
        for (char ch : word) {
            if (!curr->children.count(ch)) {
                return false;
            }
            curr = curr->children[ch];
        }
        return curr->isWord;
    }

    virtual ~SimpleTrie() {
        delete root;
    }
};

// ২. Derived Class: Advanced Trie with Prefix Matching
class AdvancedTrie : public SimpleTrie {
public:
    AdvancedTrie() : SimpleTrie() {}

    // প্রিফিক্স সার্চ মেথড (যেমন- "app" দিয়ে কোনো শব্দ শুরু হয়েছে কিনা)
    bool startsWith(string prefix) {
        TrieNode* curr = root; // Base Class protected 'root' এক্সেস করা হচ্ছে
        for (char ch : prefix) {
            if (!curr->children.count(ch)) {
                return false;
            }
            curr = curr->children[ch];
        }
        return true; // সব ক্যারেক্টার সফলভাবে পার হলে বুঝবো এই প্রিফিক্সের শব্দ আছে
    }
};

int main() {
    AdvancedTrie trie;

    cout << "--- Advanced Trie Operations ---" << endl;
    trie.insert("apple");

    // ১. সম্পূর্ণ শব্দ সার্চ
    cout << "Search 'apple': " << (trie.search("apple") ? "Found" : "Not Found") << " (Expected: Found)" << endl;
    cout << "Search 'app': " << (trie.search("app") ? "Found" : "Not Found") << " (Expected: Not Found)" << endl;

    // ২. প্রিফিক্স সার্চ (Advanced Feature from Derived Class)
    cout << "StartsWith 'app': " << (trie.startsWith("app") ? "Yes" : "No") << " (Expected: Yes)" << endl;

    // ৩. নতুন শব্দ ইনসার্ট ও সার্চ
    trie.insert("app");
    cout << "Search 'app' after insert: " << (trie.search("app") ? "Found" : "Not Found") << " (Expected: Found)" << endl;

    return 0;
}


























/**
 * Topic: System Design - LeetCode 208 (Implement Trie / Prefix Tree)
 * File: 28_Design_Trie.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 208 প্রবলেম। প্রিক্স ট্রি বা ট্রাই (Trie) হলো টেক্সট প্রোসেসিং এবং স্ট্রিং ডিরেক্টরির 
 * জন্য অত্যন্ত জনপ্রিয় এবং শক্তিশালী ডাটা স্ট্রাকচার।
 * 
 * ইনহেরিটেন্স ডিজাইন:
 * ১. Base Class `SimpleTrie`: এটি ট্রাই-এর মেইন নোড স্ট্রাকচার, শব্দ ইনসার্ট করা এবং সম্পূর্ণ শব্দ খোঁজার 
 *    বেসিক ফিচার (`insert`, `search`) কন্টেইন করে।
 * ২. Derived Class `AdvancedTrie : public SimpleTrie`: বেস ক্লাস থেকে ইনসার্ট ও সার্চ ফিচার রিইউজ করে 
 *    অতিরিক্ত `startsWith(prefix)` মেথড ইমপ্লিমেন্ট করে, যা কোনো শব্দের শুরুর অংশ (Prefix) খুঁজতে ব্যবহৃত হয়।
 */