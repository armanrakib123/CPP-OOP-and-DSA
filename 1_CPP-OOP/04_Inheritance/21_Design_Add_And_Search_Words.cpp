#include <iostream>
#include <string>
#include <vector>

using namespace std;

// ট্রাই এর নোড ডেফিনিশন
class TrieNode {
public:
    TrieNode* children[26];
    bool isEndOfWord;

    TrieNode() {
        isEndOfWord = false;
        for (int i = 0; i < 26; i++) {
            children[i] = nullptr;
        }
    }

    ~TrieNode() {
        for (int i = 0; i < 26; i++) {
            if (children[i] != nullptr) {
                delete children[i];
            }
        }
    }
};

// ১. Base Class: Standard Trie
class TrieBase {
protected:
    TrieNode* root;

public:
    TrieBase() {
        root = new TrieNode();
    }

    // বেসিক শব্দ ইনসার্ট করা
    void insert(string word) {
        TrieNode* curr = root;
        for (char ch : word) {
            int idx = ch - 'a';
            if (curr->children[idx] == nullptr) {
                curr->children[idx] = new TrieNode();
            }
            curr = curr->children[idx];
        }
        curr->isEndOfWord = true;
    }

    virtual ~TrieBase() {
        delete root;
    }
};

// ২. Derived Class: WordDictionary (TrieBase কে ইনহেরিট করছে)
class WordDictionary : public TrieBase {
private:
    // ওয়াইল্ডকার্ড সার্চের জন্য রিকার্সিভ হেল্পার মেথড
    bool searchInNode(string word, int index, TrieNode* node) {
        if (node == nullptr) return false;
        
        // যদি শব্দের শেষ প্রান্তে চলে আসি, তবে ঐ নোডে শব্দ শেষ হয়েছে কিনা দেখব
        if (index == word.length()) {
            return node->isEndOfWord;
        }

        char ch = word[index];

        // যদি ডট '.' পাওয়া যায়, তবে এটি যেকোনো অক্ষরের (a to z) সাথে ম্যাচ করতে পারে
        if (ch == '.') {
            for (int i = 0; i < 26; i++) {
                if (node->children[i] != nullptr) {
                    if (searchInNode(word, index + 1, node->children[i])) {
                        return true; // যেকোনো একটি পাথ ট্রু হলেই হবে
                    }
                }
            }
            return false;
        } 
        // স্বাভাবিক অক্ষরের ক্ষেত্রে
        else {
            int idx = ch - 'a';
            return searchInNode(word, index + 1, node->children[idx]);
        }
    }

public:
    WordDictionary() : TrieBase() {}

    // শব্দ যোগ করার জন্য বেস ক্লাসের insert ব্যবহার করছি
    void addWord(string word) {
        insert(word); // Code Reusability!
    }

    // ওয়াইল্ডকার্ড সার্চ ইন্টারফেস
    bool search(string word) {
        return searchInNode(word, 0, root);
    }
};

int main() {
    WordDictionary wd;

    // ১. শব্দ যোগ করা
    wd.addWord("bad");
    wd.addWord("dad");
    wd.addWord("mad");

    // ২. সাধারণ সার্চিং
    cout << "Search 'pad': " << (wd.search("pad") ? "Found" : "Not Found") << " (Expected: Not Found)" << endl;
    cout << "Search 'bad': " << (wd.search("bad") ? "Found" : "Not Found") << " (Expected: Found)" << endl;

    // ৩. ওয়াইল্ডকার্ড সার্চিং (ডট দিয়ে সার্চ)
    cout << "Search '.ad': " << (wd.search(".ad") ? "Found" : "Not Found") << " (Expected: Found)" << endl;
    cout << "Search 'b..': " << (wd.search("b..") ? "Found" : "Not Found") << " (Expected: Found)" << endl;

    return 0;
}
























/**
 * Topic: System Design - LeetCode 211 (Design Add and Search Words Data Structure)
 * File: 21_Design_Add_And_Search_Words.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 211 প্রবলেম। এখানে আমরা ইনহেরিটেন্স ব্যবহার করে একটি স্ট্যান্ডার্ড ট্রাই (Trie) বেস 
 * ক্লাস থেকে 'WordDictionary' চাইল্ড ক্লাস তৈরি করব।
 * 
 * ইনহেরিটেন্স ডিজাইন:
 * ১. Base Class `Trie`: স্ট্যান্ডার্ড ট্রাই স্ট্রাকচার মেইনটেইন করবে। এতে শব্দ ইনসার্ট করার বেসিক লজিক থাকবে।
 * ২. Derived Class `WordDictionary : public Trie`: বেস ক্লাস থেকে কোড রিইউজ (Reuse) করবে এবং অতিরিক্ত 
 *    ওয়াইল্ডকার্ড ডট ('.') সার্চ ফিচার যোগ করার জন্য সার্চ মেথডটিকে রিকার্সিভলি এক্সটেন্ড করবে। 
 *    (ডট '.' থাকলে যেকোনো অক্ষরের সাথে ম্যাচ করা সম্ভব হবে)।
 */