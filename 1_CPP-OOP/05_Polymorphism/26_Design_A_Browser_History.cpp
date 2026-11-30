#include <iostream>
#include <string>
#include <vector>

using namespace std;

// ১. Base Interface
class BrowserHistoryBase {
public:
    virtual void visit(string url) = 0;
    virtual string back(int steps) = 0;
    virtual string forward(int steps) = 0;
    virtual ~BrowserHistoryBase() {}
};

// ২. Concrete Implementation (Vector-based)
class VectorBrowserHistory : public BrowserHistoryBase {
private:
    vector<string> history;
    int currentIndex;

public:
    VectorBrowserHistory(string homepage) {
        history.push_back(homepage);
        currentIndex = 0;
    }

    // নতুন পেজে গেলে সামনের সব ফরওয়ার্ড হিস্ট্রি মুছে যায়
    void visit(string url) override {
        // বর্তমান ইনডেক্সের পরের সব এলিমেন্ট মুছে ফেলা (O(N) in worst case, but manageable)
        history.erase(history.begin() + currentIndex + 1, history.end());
        
        history.push_back(url);
        currentIndex++;
        cout << "[Visit] Navigated to: " << url << endl;
    }

    // Back বাটনে ক্লিক করা (O(1) Time)
    string back(int steps) override {
        // ইনডেক্স যেন 0 এর নিচে না যায়
        currentIndex = max(0, currentIndex - steps);
        cout << "[Back " << steps << "] Returned to: " << history[currentIndex] << endl;
        return history[currentIndex];
    }

    // Forward বাটনে ক্লিক করা (O(1) Time)
    string forward(int steps) override {
        // ইনডেক্স যেন ভেক্টরের সাইজের বাইরে না যায়
        int lastIndex = history.size() - 1;
        currentIndex = min(lastIndex, currentIndex + steps);
        cout << "[Forward " << steps << "] Went to: " << history[currentIndex] << endl;
        return history[currentIndex];
    }
};

int main() {
    cout << "--- Browser History System (Polymorphic Vector Implementation) ---" << endl;

    // পলিমরফিক পয়েন্টার
    BrowserHistoryBase* browser = new VectorBrowserHistory("leetcode.com");

    browser->visit("google.com");
    browser->visit("facebook.com");
    browser->visit("youtube.com");

    // youtube -> facebook
    browser->back(1);

    // facebook -> leetcode (যেহেতু ১ স্টেপ ব্যাক করলে google, ২ স্টেপ ব্যাক করলে leetcode)
    browser->back(1);

    // leetcode -> facebook
    browser->forward(1);

    // নতুন পেজে গেলে আগের ফরওয়ার্ড হিস্ট্রি (youtube) মুছে যাবে
    browser->visit("linkedin.com");

    // linkedin -> youtube এ যাওয়ার চেষ্টা (কিন্তু youtube আর নেই, তাই linkedin এই থাকবে অথবা max forward যাবে)
    browser->forward(2);

    // linkedin -> google -> leetcode
    browser->back(2);

    delete browser;
    return 0;
}

























/**
 * Topic: System Design - LeetCode 1472 (Design Browser History) using Polymorphism
 * File: 26_Design_A_Browser_History.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 1472 প্রবলেম। আমরা আগে Doubly Linked List দিয়ে এটি সমাধান করেছিলাম। 
 * এবার আমরা পলিমরফিজম ব্যবহার করে এর একটি Vector-based আর্কিটেকচার তৈরি করব।
 * 
 * ইনহেরিটেন্স ও পলিমরফিজম ডিজাইন:
 * ১. Base Class `BrowserHistoryBase`: এটি ব্রাউজারের নেভিগেশন (visit, back, forward) এর 
 *    পলিমরফিক ইন্টারফেস ডিফাইন করে।
 * ২. Derived Class `VectorBrowserHistory`: এটি ইন্টারফেসটিকে ইনহেরিট করে। লিংকড লিস্টের বদলে 
 *    এটি একটি `vector` এবং একটি কারেন্ট `index` ভ্যারিয়েবল ব্যবহার করে অত্যন্ত দ্রুত O(1) নেভিগেশন 
 *    সম্পন্ন করে।
 */