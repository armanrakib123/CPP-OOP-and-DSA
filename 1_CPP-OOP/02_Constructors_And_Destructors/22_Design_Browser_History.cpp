#include <iostream>
#include <string>

using namespace std;

class BrowserHistory {
private:
    struct Node {
        string url;
        Node* prev;
        Node* next;

        Node(string val) : url(val), prev(nullptr), next(nullptr) {}
    };

    Node* current; // বর্তমান পেজ নির্দেশক

    // কারেন্ট নোডের সামনের সব নোড ধ্বংস করার জন্য প্রাইভেট হেল্পার মেথড (মেমরি ক্লিনআপ)
    void clearForwardHistory(Node* node) {
        Node* temp = node;
        while (temp != nullptr) {
            Node* nextNode = temp->next;
            delete temp;
            temp = nextNode;
        }
    }

public:
    BrowserHistory(string homepage) {
        current = new Node(homepage);
    }

    // ব্রাউজারের সম্পূর্ণ মেমরি ক্লিন করার জন্য ডেস্ট্রাক্টর
    ~BrowserHistory() {
        // ১. প্রথমে লিস্টের একদম শুরুতে ব্যাক করব
        while (current->prev != nullptr) {
            current = current->prev;
        }
        // ২. শুরু থেকে শেষ পর্যন্ত সব নোড ডিলিট করব
        clearForwardHistory(current);
        cout << "[BrowserHistory Destructor] All browser history nodes safely deallocated from heap." << endl;
    }

    void visit(string url) {
        // ১. কারেন্ট নোডের সামনে যদি কোনো ফরওয়ার্ড হিস্ট্রি থাকে, তা ডিলিট করব (মেমরি ক্লিন)
        if (current->next != nullptr) {
            clearForwardHistory(current->next);
            current->next = nullptr;
        }

        // ২. নতুন নোড তৈরি এবং লিঙ্ক করা
        Node* newNode = new Node(url);
        current->next = newNode;
        newNode->prev = current;
        current = newNode; // বর্তমান পেজ আপডেট
    }

    string back(int steps) {
        while (steps > 0 && current->prev != nullptr) {
            current = current->prev;
            steps--;
        }
        return current->url;
    }

    string forward(int steps) {
        while (steps > 0 && current->next != nullptr) {
            current = current->next;
            steps--;
        }
        return current->url;
    }
};

int main() {
    BrowserHistory* browser = new BrowserHistory("leetcode.com");

    cout << "Visiting google.com and then youtube.com..." << endl;
    browser->visit("google.com");
    browser->visit("youtube.com");

    cout << "Back 1 step: " << browser->back(1) << " (Expected: google.com)" << endl;
    cout << "Back 1 step: " << browser->back(1) << " (Expected: leetcode.com)" << endl;
    cout << "Forward 1 step: " << browser->forward(1) << " (Expected: google.com)" << endl;

    // নতুন ভিজিট করলে গুগল এর পরের ফরওয়ার্ড হিস্ট্রি (youtube.com) মুছে যাবে
    cout << "\nVisiting facebook.com..." << endl;
    browser->visit("facebook.com"); 

    cout << "Forward 1 step: " << browser->forward(1) << " (Expected: facebook.com, as youtube.com is cleared)" << endl;
    cout << "Back 2 steps: " << browser->back(2) << " (Expected: leetcode.com)" << endl;

    delete browser; // ডেস্ট্রাক্টর রান হবে এবং মেমরি লিক এড়াবে
    return 0;
}

























/**
 * Topic: Class Design - LeetCode 1472 (Design Browser History)
 * File: 22_Design_Browser_History.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 1472 (Design Browser History) প্রবলেম।
 * আমরা ডাবলি লিঙ্কড লিস্ট (DLL) ব্যবহার করে ব্রাউজারের হিস্ট্রি ব্যাক এবং ফরওয়ার্ড নেভিগেশন ডিজাইন করব।
 * 
 * ডাইনামিক মেমরি ম্যানেজমেন্ট চ্যালেঞ্জ (Interview Corner):
 * ১. `visit(url)`: নতুন লিঙ্কে যাওয়ার সময়, কারেন্ট পেজের সামনের সমস্ত ফরওয়ার্ড হিস্ট্রি (forward nodes) মুছে ফেলতে হবে। 
 *    মেমরি লিক এড়াতে আমাদের অবশ্যই সেই ফরওয়ার্ড লিঙ্কড লিস্টটি ট্রাভার্স করে নোডগুলো `delete` করতে হবে।
 * ২. `back(steps)`: কারেন্ট নোড থেকে পেছনের দিকে (prev) সর্বোচ্চ steps বার পিছিয়ে যাব।
 * ৩. `forward(steps)`: সামনের দিকে (next) সর্বোচ্চ steps বার এগিয়ে যাব।
 * ৪. `~BrowserHistory()`: ক্লাস অবজেক্ট ধ্বংস করার সময় পুরো হিস্ট্রির মেমরি মুক্ত করতে হবে। 
 *    এজন্য আমরা লিস্টের একদম শুরুতে (Start node) ফিরে যাব এবং একে একে সব নোড ডিলিট করব।
 */