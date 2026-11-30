#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <set>
#include <algorithm>

using namespace std;

// ট্রাই নোড
class AutoNode {
public:
    // স্পেস ' ' সহ ক্যারেক্টার ম্যাপ করার জন্য map ব্যবহার করা সহজ
    unordered_map<char, AutoNode*> children;
    unordered_map<string, int> sentenceCounts; // এই নোডটি পার হয়ে যাওয়া সেন্টেন্সের কাউন্টার
};

// ১. Base Class
class PrefixTrie {
protected:
    AutoNode* root;

public:
    PrefixTrie() {
        root = new AutoNode();
    }

    // বাক্য ইনসার্ট করা এবং তার কাউন্ট আপডেট করা
    void insert(string sentence, int count) {
        AutoNode* curr = root;
        for (char ch : sentence) {
            if (!curr->children.count(ch)) {
                curr->children[ch] = new AutoNode();
            }
            curr = curr->children[ch];
            curr->sentenceCounts[sentence] += count; // এই রুটের সমস্ত নোডে কাউন্টার আপডেট
        }
    }
};

// ২. Derived Class
class AutocompleteSystem : public PrefixTrie {
private:
    string currentInput;
    AutoNode* currentNode;
    bool isInvalidPath;

    // সর্টিংয়ের জন্য কাস্টম কম্প্যারেটর লজিক
    struct Compare {
        bool operator()(const pair<string, int>& a, const pair<string, int>& b) const {
            if (a.second != b.second) {
                return a.second > b.second; // বেশি সার্চ হওয়া সেন্টেন্স আগে আসবে
            }
            return a.first < b.first; // সমান হলে ডিকশনারি বা অ্যালফাবেটিকাল অর্ডারে ছোটটি আগে আসবে
        }
    };

public:
    AutocompleteSystem(vector<string> sentences, vector<int> times) : PrefixTrie() {
        currentInput = "";
        currentNode = root;
        isInvalidPath = false;
        
        // বেস ক্লাসের ইনসার্ট মেথড ব্যবহার করে ডেটা লোড
        for (size_t i = 0; i < sentences.size(); i++) {
            insert(sentences[i], times[i]);
        }
    }

    // ইউজার যখন কোনো ক্যারেক্টার ইনপুট দেয়
    vector<string> input(char c) {
        if (c == '#') {
            // বাক্য টাইপ শেষ, নতুন বাক্য হিসেবে সিস্টেমে ইনসার্ট করা হচ্ছে
            insert(currentInput, 1);
            
            // স্টেট রিসেট (পরবর্তী বাক্যের জন্য)
            currentInput = "";
            currentNode = root;
            isInvalidPath = false;
            return {};
        }

        currentInput += c;

        // যদি আগে থেকেই ইনভ্যালিড পাথ হয়ে থাকে
        if (isInvalidPath || !currentNode->children.count(c)) {
            isInvalidPath = true;
            return {};
        }

        // পাথে এগিয়ে যাওয়া
        currentNode = currentNode->children[c];

        // বর্তমান নোডে থাকা সমস্ত ম্যাচ করা সেন্টেন্সকে সর্ট করার জন্য সেটে রাখা হচ্ছে
        set<pair<string, int>, Compare> sortedResults;
        for (auto& p : currentNode->sentenceCounts) {
            sortedResults.insert({p.first, p.second});
        }

        // টপ ৩টি রেজাল্ট নেওয়া
        vector<string> result;
        int count = 0;
        for (auto& p : sortedResults) {
            if (count == 3) break;
            result.push_back(p.first);
            count++;
        }

        return result;
    }
};

int main() {
    vector<string> sentences = {"i love you", "island", "ironman", "i love leetcode"};
    vector<int> times = {5, 3, 2, 2};

    cout << "--- Initializing Autocomplete System ---" << endl;
    AutocompleteSystem sys(sentences, times);

    // ১. ইউজার 'i' টাইপ করল
    cout << "\nTyping 'i':" << endl;
    for (string s : sys.input('i')) cout << "  -> " << s << endl;

    // ২. ইউজার স্পেস ' ' টাইপ করল
    cout << "\nTyping ' ' (space):" << endl;
    for (string s : sys.input(' ')) cout << "  -> " << s << endl;

    // ৩. ইউজার 'a' টাইপ করল (কোনো ম্যাচ নেই)
    cout << "\nTyping 'a':" << endl;
    for (string s : sys.input('a')) cout << "  -> " << s << endl;

    // ৪. টাইপিং শেষ করার জন্য '#' পাঠানো
    sys.input('#');
    cout << "\nInput committed to database." << endl;

    return 0;
}



























/**
 * Topic: System Design - LeetCode 642 (Design Search Autocomplete System)
 * File: 22_Design_Search_Autocomplete_System.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 642 প্রবলেম। সার্চ ইঞ্জিনে (যেমন Google Search) আমরা যখন কোনো কিছু টাইপ করা শুরু করি, 
 * তখন পপুলারিটি (Search Frequency) অনুযায়ী সাজেস্ট করার সিস্টেমটি কিভাবে কাজ করে তা এখানে ডিজাইন করব।
 * 
 * ইনহেরিটেন্স ডিজাইন:
 * ১. Base Class `PrefixTrie`: শব্দ ইনসার্ট করা এবং নির্দিষ্ট প্রিফিক্স বা অংশ দিয়ে শুরু হওয়া সমস্ত বাক্য 
 *    খুঁজে বের করার মেকানিজম বা কোড ধারণ করে।
 * ২. Derived Class `AutocompleteSystem : public PrefixTrie`: টাইপিং স্ট্যাটাস ও ইনপুট বাফার ধরে রাখে। 
 *    ইউজার যখনই ক্যারেক্টার টাইপ করবে, সে প্যারেন্ট ক্লাসের ফাইন্ডার ব্যবহার করে রিকমেন্ডেড বাক্যগুলো এনে 
 *    তাদের সার্চ সংখ্যা (Hotness) অনুযায়ী সাজিয়ে টপ ৩টি শো করবে।
 */