#include <iostream>
#include <stack>
#include <algorithm>

using namespace std;

class MinStack {
private:
    stack<int> mainStack;
    stack<int> minStack;

public:
    // কন্সট্রাক্টর
    MinStack() {
        // শুরুতে কিছুই করার দরকার নেই, C++ নিজে থেকেই স্ট্যাক ইনিশিয়ালাইজ করে।
    }
    
    // নতুন উপাদান স্ট্যাকে ঢোকানো
    void push(int val) {
        mainStack.push(val);
        
        // যদি minStack খালি হয়, তবে এটাই এখন পর্যন্ত সবচেয়ে ছোট
        if (minStack.empty()) {
            minStack.push(val);
        } else {
            // না হলে বর্তমান ভ্যালু এবং আগের মিনিমামের মধ্যে যেটি ছোট, সেটি পুশ করব
            int currentMin = min(val, minStack.top());
            minStack.push(currentMin);
        }
    }
    
    // ওপরের উপাদানটি ফেলে দেওয়া
    void pop() {
        // দুটো থেকেই ডিলিট করতে হবে যাতে ব্যালেন্স ঠিক থাকে
        mainStack.pop();
        minStack.pop();
    }
    
    // ওপরের উপাদানটি রিটার্ন করা
    int top() {
        return mainStack.top();
    }
    
    // সবচেয়ে ছোট উপাদানটি রিটার্ন করা
    int getMin() {
        return minStack.top();
    }
};

// টেস্টিং ফাংশন
int main() {
    MinStack* minStack = new MinStack();
    
    cout << "Pushing -2, 0, -3 into MinStack..." << endl;
    minStack->push(-2);
    minStack->push(0);
    minStack->push(-3);
    
    cout << "Current Min: " << minStack->getMin() << endl; // Output: -3
    
    cout << "Popping top element..." << endl;
    minStack->pop();
    
    cout << "Top Element: " << minStack->top() << endl;    // Output: 0
    cout << "Current Min: " << minStack->getMin() << endl; // Output: -2
    
    delete minStack;
    return 0;
}






















/*
 * Problem: 155. Min Stack (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আমাদের এমন একটি স্ট্যাক ডিজাইন করতে হবে যা সাধারণ push, pop এবং top অপারেশনগুলো করতে পারে। 
 * এর সাথে সাথে getMin() নামে একটি ফাংশন থাকতে হবে যা স্ট্যাকের সবচেয়ে ছোট (minimum) উপাদানটি O(1) টাইমে রিটার্ন করবে।
 * 
 * Optimal Approach (Two Stacks):
 * সাধারণ স্ট্যাকে আমরা শুধু ওপরের ডেটা পাই, ভেতরের ডেটা খুঁজতে হলে O(n) সময় লাগবে। 
 * তাই আমরা দুটি স্ট্যাক ব্যবহার করব:
 * ১. mainStack: এটি সাধারণ স্ট্যাকের মতো সব ডেটা রাখবে।
 * ২. minStack: এটি যেকোনো মুহূর্তে স্ট্যাকের মিনিমাম ভ্যালুটি তার টপে (top) ধরে রাখবে।
 * 
 * কাজ করার নিয়ম:
 * - Push: mainStack এ নতুন ভ্যালু রাখব। minStack এ রাখব বর্তমান ভ্যালু এবং minStack এর পুরনো টপের মধ্যে যেটি ছোট সেটি।
 * - Pop: দুটো স্ট্যাক থেকেই টপ এলিমেন্ট ফেলে দেব।
 * - Top: mainStack এর টপ রিটার্ন করব।
 * - GetMin: minStack এর টপ রিটার্ন করব।
 * 
 * Time Complexity: O(1) - প্রতিটি ফাংশনের জন্য।
 * Space Complexity: O(n) - কারণ আমরা এক্সট্রা একটি স্ট্যাক ব্যবহার করছি।
 */