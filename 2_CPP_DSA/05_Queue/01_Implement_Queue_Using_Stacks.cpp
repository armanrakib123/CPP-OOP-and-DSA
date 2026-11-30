#include <iostream>
#include <stack>

using namespace std;


class MyQueue {
private:
    stack<int> inputStack;
    stack<int> outputStack;

    // Helper function to transfer elements if needed
    void transferIfNeeded() {
        if (outputStack.empty()) {
            while (!inputStack.empty()) {
                outputStack.push(inputStack.top());
                inputStack.pop();
            }
        }
    }

public:
    MyQueue() {
        // Constructor
    }
    
    // Push element x to the back of queue.
    void push(int x) {
        inputStack.push(x);
    }
    
    // Removes the element from in front of queue and returns that element.
    int pop() {
        transferIfNeeded(); // প্রয়োজন হলে ট্রান্সফার করা
        int topElement = outputStack.top();
        outputStack.pop();
        return topElement;
    }
    
    // Get the front element.
    int peek() {
        transferIfNeeded();
        return outputStack.top();
    }
    
    // Returns whether the queue is empty.
    bool empty() {
        // দুটি স্ট্যাকই খালি হলে তবেই কিউ খালি
        return inputStack.empty() && outputStack.empty();
    }
};

// টেস্টিং ফাংশন
int main() {
    MyQueue* obj = new MyQueue();
    obj->push(1);
    obj->push(2);
    cout << "Peek: " << obj->peek() << endl; // Output: 1
    cout << "Pop: " << obj->pop() << endl;   // Output: 1
    cout << "Empty? " << (obj->empty() ? "Yes" : "No") << endl; // Output: No
    delete obj;
    return 0;
}




























/*
 * Problem: 232. Implement Queue using Stacks (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * Queue হলো FIFO (First In First Out) ডেটা স্ট্রাকচার, অর্থাৎ যে আগে আসবে সে আগে যাবে।
 * Stack হলো LIFO (Last In First Out) ডেটা স্ট্রাকচার, অর্থাৎ যে শেষে আসবে সে আগে যাবে।
 * আমাদের দুটি Stack ব্যবহার করে Queue এর আচরণ (behavior) তৈরি করতে হবে।
 * 
 * Optimal Approach (Amortized O(1) Pop/Peek):
 * আমরা দুটি Stack নেব: `inputStack` এবং `outputStack`।
 * ১. Push অপারেশন: সবসময় নতুন ডেটা `inputStack` এ রাখব। (Time: O(1))
 * ২. Pop / Peek অপারেশন: Queue তে সবচেয়ে পুরনো ডেটা দরকার, যা `inputStack` এর একদম নিচে থাকে।
 *    তাই আমরা প্রথমে চেক করব `outputStack` খালি কি না।
 *    - যদি খালি হয়, তবে `inputStack` এর সব ডেটা একে একে পপ করে `outputStack` এ পুশ করব।
 *      এর ফলে সবচেয়ে পুরনো ডেটাটি `outputStack` এর টপে চলে আসবে!
 *    - আর যদি `outputStack` খালি না হয়, তবে সরাসরি সেখান থেকে টপ এলিমেন্ট পপ/পিক করব।
 * 
 * Time Complexity: Push -> O(1), Pop/Peek -> Amortized O(1) (কখনো কখনো O(n) লাগলেও গড়ে O(1))।
 * Space Complexity: O(n) - ডেটা স্টোর করার জন্য।
 */