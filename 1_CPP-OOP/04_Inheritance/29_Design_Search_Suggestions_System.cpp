#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <map>

using namespace std;

// ট্রাই নোড ডেফিনিশন
class SuggestNode {
public:
    map<char, SuggestNode*> children; // map ব্যবহার করলে ক্যারেক্টারগুলো অটো সর্টেড থাকে (Lexicographical)
    vector<string> suggestions;       // প্রতিটি নোডে টপ ৩টি প্রডাক্ট সাজেশন আগেই স্টোর করে রাখা যায়
};

// ১. Base Class: Trie Data Structure
class TrieBase {
protected:
    SuggestNode* root;

public:
    TrieBase() {
        root = new SuggestNode();
    }

    // প্রোডাক্ট লিস্ট সর্ট করে ট্রাইতে ইনসার্ট করা যাতে প্রতি নোডে সর্টেড ডাটা ঢোকে
    void insert(string product) {
        SuggestNode* curr = root;
        for (char ch : product) {
            if (!curr->children.count(ch)) {
                curr->children[ch] = new SuggestNode();
            }
            curr = curr->children[ch];
            
            // নোডের সাজেশন ভেক্টরে ৩টির কম সাজেশন থাকলে যোগ করা (সর্টেড অর্ডারে)
            if (curr->suggestions.size() < 3) {
                curr->suggestions.push_back(product);
            }
        }
    }

    virtual ~TrieBase() {
        // ডেসট্রাক্টরে রিকাসিভ মেমরি ফ্রি করা উচিত (এখানে ডেমো আকারে মূল লুপেই ফোকাস করছি)
    }
};

// ২. Derived Class: SearchSuggestionsSystem
class SearchSuggestionsSystem : public TrieBase {
public:
    SearchSuggestionsSystem(vector<string>& products) : TrieBase() {
        // প্রডাক্ট লিস্ট সর্ট করে নেওয়া হচ্ছে
        sort(products.begin(), products.end());
        for (string prod : products) {
            insert(prod); // Base class insert call
        }
    }

    // টাইপ করা শব্দের জন্য সাজেশন লিস্ট জেনারেট করা
    vector<vector<string>> getSuggestions(string searchWord) {
        vector<vector<string>> result;
        SuggestNode* curr = root;
        bool outOfPath = false;

        for (char ch : searchWord) {
            // যদি ট্রাই পাথের বাইরে চলে যায়
            if (outOfPath || !curr->children.count(ch)) {
                outOfPath = true;
                result.push_back({}); // খালি সাজেশন যোগ
            } else {
                curr = curr->children[ch];
                result.push_back(curr->suggestions); // নোডে আগে থেকে সেভ করা টপ ৩ সাজেশন নেওয়া
            }
        }
        return result;
    }
};

int main() {
    vector<string> products = {"mobile", "mouse", "moneypot", "monitor", "mousepad"};
    string searchWord = "mouse";

    cout << "--- Initializing Search Suggestions System ---" << endl;
    SearchSuggestionsSystem system(products);

    // সাজেশন কুয়েরি চালানো
    cout << "\nSearching for '" << searchWord << "':" << endl;
    vector<vector<string>> suggestions = system.getSuggestions(searchWord);

    for (size_t i = 0; i < searchWord.length(); i++) {
        cout << "Typed so far: \"" << searchWord.substr(0, i + 1) << "\"" << endl;
        cout << "  Suggestions: ";
        for (string val : suggestions[i]) {
            cout << val << ", ";
        }
        cout << endl;
    }

    return 0;
}































/**
 * Topic: System Design - LeetCode 1268 (Search Suggestions System)
 * File: 29_Design_Search_Suggestions_System.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 1268 প্রবলেম। এটিও একটি জনপ্রিয় সিস্টেম ডিজাইন প্রশ্ন (যেমন অ্যামাজন বা গুগল-এর সার্চ 
 * সাজেশন মেকানিজম)।
 * 
 * ইনহেরিটেন্স ডিজাইন:
 * ১. Base Class `TrieBase`: ট্রাই নোড তৈরি, প্রোডাক্ট ইনসার্ট এবং নির্দিষ্ট প্রিফিক্স দিয়ে শুরু হওয়া 
 *    সমস্ত প্রডাক্ট খোঁজার সাধারণ অ্যালগরিদম ও মেথড ধারণ করে।
 * ২. Derived Class `SearchSuggestionsSystem : public TrieBase`: বেস ক্লাসের ফাংশন ব্যবহার করে 
 *    টাইপ করার প্রতিটি ক্যারেক্টার ইনপুটের জন্য সর্বোচ্চ ৩টি ছোট ডিকশনারি সিকোয়েন্সের (Lexicographically sorted) 
 *    প্রোডাক্ট সাজেশন জেনারেট করে।
 */