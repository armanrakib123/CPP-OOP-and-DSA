#include <iostream>
#include <vector>
#include <stack>
#include <queue>

using namespace std;

// ১. Abstract Interface (ক্লায়েন্টের জন্য)
class IDinnerPlates {
public:
    virtual void push(int val) = 0;
    virtual int pop() = 0;
    virtual int popAtStack(int index) = 0;
    virtual ~IDinnerPlates() {}
};

// ২. Concrete Implementation
class DinnerPlates : public IDinnerPlates {
private:
    int capacity;
    vector<stack<int>> stacks; 
    
    // Min-Heap: কোন কোন স্ট্যাকে জায়গা ফাঁকা আছে, তাদের ইনডেক্স ট্র্যাক করবে
    priority_queue<int, vector<int>, greater<int>> availableStacks;

public:
    DinnerPlates(int cap) : capacity(cap) {}

    void push(int val) override {
        // ফাঁকা স্ট্যাকের হিপটি আপডেট করা (যদি কোনো স্ট্যাক ফুল হয়ে গিয়ে থাকে)
        while (!availableStacks.empty() && availableStacks.top() < stacks.size() 
               && stacks[availableStacks.top()].size() == capacity) {
            availableStacks.pop();
        }

        // যদি কোনো ফাঁকা স্ট্যাক না থাকে
        if (availableStacks.empty()) {
            stack<int> newStack;
            newStack.push(val);
            stacks.push_back(newStack);
            
            // যদি ক্যাপাসিটি ১ এর বেশি হয়, তবে এই নতুন স্ট্যাকেও জায়গা আছে
            if (capacity > 1) {
                availableStacks.push(stacks.size() - 1);
            }
            cout << "[Push] Pushed " << val << " into NEW stack index " << stacks.size() - 1 << endl;
        } else {
            // যদি ফাঁকা স্ট্যাক থাকে, তবে সবচেয়ে বামের (ছোট ইনডেক্স) স্ট্যাকে পুশ করব
            int index = availableStacks.top();
            stacks[index].push(val);
            cout << "[Push] Pushed " << val << " into EXISTING stack index " << index << endl;
        }
    }

    int pop() override {
        // সবার শেষের স্ট্যাক থেকে পপ করব (যদি সেটি ফাঁকা না হয়)
        while (!stacks.empty() && stacks.back().empty()) {
            stacks.pop_back();
        }

        if (stacks.empty()) return -1; // কোনো প্লেট নেই

        int val = stacks.back().top();
        stacks.back().pop();
        
        // যেহেতু শেষের স্ট্যাক থেকে পপ করলাম, সেখানে এখন জায়গা তৈরি হলো
        availableStacks.push(stacks.size() - 1);
        
        cout << "[Pop] Popped " << val << " from rightmost stack." << endl;
        return val;
    }

    int popAtStack(int index) override {
        // যদি ইনডেক্স ভ্যালিড না হয় বা স্ট্যাক ফাঁকা হয়
        if (index >= stacks.size() || stacks[index].empty()) {
            return -1;
        }

        int val = stacks[index].top();
        stacks[index].pop();
        
        // এই স্ট্যাকে একটি জায়গা তৈরি হলো, তাই হিপে ইনডেক্সটি পুশ করলাম
        availableStacks.push(index);
        
        cout << "[PopAtStack] Popped " << val << " from stack index " << index << "." << endl;
        return val;
    }
};

int main() {
    cout << "--- Dinner Plate Stacks System ---" << endl;

    // প্রতিটি স্ট্যাকের ক্যাপাসিটি ২
    IDinnerPlates* plates = new DinnerPlates(2);

    plates->push(1); // Stack 0
    plates->push(2); // Stack 0 (Full)
    plates->push(3); // Stack 1
    plates->push(4); // Stack 1 (Full)
    plates->push(5); // Stack 2

    // Stack 0 থেকে পপ করা (1, 2 এর মধ্যে 2 পপ হবে। Stack 0 তে জায়গা তৈরি হবে)
    plates->popAtStack(0);

    // এখন পুশ করলে সেটি Stack 0 তে যাওয়া উচিত (যেহেতু Min-Heap এ ইনডেক্স 0 আছে)
    plates->push(20);

    plates->push(21); // Stack 2

    plates->pop(); // Stack 2 থেকে 21 পপ হবে
    plates->pop(); // Stack 2 থেকে 5 পপ হবে

    delete plates;
    return 0;
}






















/**
 * Topic: System Design - LeetCode 1172 (Dinner Plate Stacks) using Abstraction
 * File: 24_Design_Dinner_Plate_Stacks.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 1172 প্রবলেম (Hard)। ডিনার প্লেটের স্ট্যাকের মতো একটি সিস্টেম ডিজাইন করতে হবে, 
 * যেখানে প্রতিটি স্ট্যাকের একটি নির্দিষ্ট ক্যাপাসিটি আছে। যদি স্ট্যাক ফুল হয়ে যায়, তবে ডানপাশে নতুন 
 * স্ট্যাকে প্লেট রাখা হবে। আবার `popAtStack(index)` কল করে মাঝখান থেকে প্লেট সরিয়ে ফেলা যাবে, 
 * ফলে ওই স্ট্যাকে আবার জায়গা তৈরি হবে।
 * 
 * অ্যাবস্ট্রাকশন:
 * ইউজারের কাছে শুধু `push()` এবং `pop()` মেথড এক্সপোজ করা হবে। ভেতরে কোন স্ট্যাকে জায়গা 
 * খালি আছে তা খোঁজার জন্য আমরা একটি Min-Heap (priority_queue) ব্যবহার করব, যা সম্পূর্ণ হাইড করা থাকবে।
 */