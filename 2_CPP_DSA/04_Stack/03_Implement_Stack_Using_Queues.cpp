#include <iostream>
#include <queue>

using namespace std;

class MyStack {
private:
    queue<int> q;

public:
    MyStack() {
        // Constructor
    }
    
    // Push element x onto stack.
    void push(int x) {
        // প্রথমে এলিমেন্টটি যোগ করি
        q.push(x);
        
        // আগের সবগুলো এলিমেন্টকে তুলে এনে পেছনে বসিয়ে দিই
        // এর ফলে নতুন এলিমেন্টটি একদম সামনে (front) চলে আসবে
        int size = q.size();
        for (int i = 0; i < size - 1; i++) {
            q.push(q.front());
            q.pop();
        }
    }
    
    // Removes the element on top of the stack and returns that element.
    int pop() {
        int topElement = q.front();
        q.pop();
        return topElement;
    }
    
    // Get the top element.
    int top() {
        return q.front();
    }
    
    // Returns whether the stack is empty.
    bool empty() {
        return q.empty();
    }
};

// টেস্টিং ফাংশন
int main() {
    MyStack* obj = new MyStack();
    
    cout << "Pushing 1 and 2..." << endl;
    obj->push(1);
    obj->push(2);
    
    cout << "Top element is: " << obj->top() << endl;   // Output: 2
    cout << "Popping element: " << obj->pop() << endl;  // Output: 2
    cout << "Is stack empty? " << (obj->empty() ? "Yes" : "No") << endl; // Output: No
    
    delete obj;
    return 0;
}






















/*
 * Problem: 225. Implement Stack using Queues (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * Stack কাজ করে LIFO (Last In First Out) নিয়মে, অর্থাৎ সবশেষে যা আসবে, সবার আগে তা যাবে।
 * Queue কাজ করে FIFO (First In First Out) নিয়মে।
 * আমাদের Queue ব্যবহার করে Stack এর আচরণ তৈরি করতে হবে। 
 * 
 * Optimal Approach (Using Single Queue):
 * আমরা একটিমাত্র Queue ব্যবহার করেই এই কাজটি করতে পারি।
 * যখনই আমরা নতুন কোনো উপাদান (x) push করব:
 * ১. প্রথমে Queue তে x কে push করব।
 * ২. এরপর Queue এর আগের থাকা সবগুলো উপাদানকে (সাইজ - ১ বার) একে একে পপ (pop) করে আবার একই Queue তে পুশ (push) করব।
 * এর ফলে নতুন উপাদানটি Queue এর সামনের দিকে (front) চলে আসবে, ঠিক যেমনটি Stack এর টপে (top) থাকে।
 * 
 * Time Complexity: Push এর জন্য O(n), Pop/Top এর জন্য O(1)। 
 * Space Complexity: O(n) - একটি Queue এর জন্য।
 */