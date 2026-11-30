#include <iostream>
#include <vector>

using namespace std;


class MyCircularDeque {
private:
    vector<int> q;
    int head, tail, count, capacity;

public:
    MyCircularDeque(int k) {
        capacity = k;
        q.assign(k, 0);
        head = 0;
        tail = capacity - 1; // শুরুতে tail কে capacity-1 এ রাখলে প্রথম insertLast এ tail 0 হবে (head এর সাথে মিলবে)
        count = 0;
    }
    
    bool insertFront(int value) {
        if (isFull()) return false;
        
        // Circular decrement for head
        head = (head - 1 + capacity) % capacity;
        q[head] = value;
        count++;
        return true;
    }
    
    bool insertLast(int value) {
        if (isFull()) return false;
        
        // Circular increment for tail
        tail = (tail + 1) % capacity;
        q[tail] = value;
        count++;
        return true;
    }
    
    bool deleteFront() {
        if (isEmpty()) return false;
        
        // Circular increment for head
        head = (head + 1) % capacity;
        count--;
        return true;
    }
    
    bool deleteLast() {
        if (isEmpty()) return false;
        
        // Circular decrement for tail
        tail = (tail - 1 + capacity) % capacity;
        count--;
        return true;
    }
    
    int getFront() {
        if (isEmpty()) return -1;
        return q[head];
    }
    
    int getRear() {
        if (isEmpty()) return -1;
        return q[tail];
    }
    
    bool isEmpty() {
        return count == 0;
    }
    
    bool isFull() {
        return count == capacity;
    }
};

// টেস্টিং ফাংশন
int main() {
    MyCircularDeque* obj = new MyCircularDeque(3);
    cout << "insertLast 1: " << obj->insertLast(1) << endl;   // Output: 1 (True)
    cout << "insertLast 2: " << obj->insertLast(2) << endl;   // Output: 1 (True)
    cout << "insertFront 3: " << obj->insertFront(3) << endl; // Output: 1 (True)
    cout << "insertFront 4: " << obj->insertFront(4) << endl; // Output: 0 (False, Full)
    cout << "getRear: " << obj->getRear() << endl;            // Output: 2
    cout << "isFull: " << obj->isFull() << endl;              // Output: 1 (True)
    cout << "deleteLast: " << obj->deleteLast() << endl;      // Output: 1 (True)
    cout << "insertFront 4: " << obj->insertFront(4) << endl; // Output: 1 (True)
    cout << "getFront: " << obj->getFront() << endl;          // Output: 4
    
    delete obj;
    return 0;
}






















/*
 * Problem: 641. Design Circular Deque (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * Circular Deque (Double Ended Queue) হলো এমন একটি Circular Queue যেখানে 
 * আমরা সামনে (front) এবং পেছনে (rear) দুই দিক দিয়েই ডেটা ঢোকাতে (insert) এবং বের করতে (delete) পারি।
 * 
 * Optimal Approach (Using Array):
 * আগের Circular Queue এর মতোই ফিক্সড Array ব্যবহার করব।
 * - Insert Front: `head` কে এক ঘর পেছনে (বামদিকে) নিতে হবে। যেহেতু Circular, তাই 0 এর পেছনে গেলে capacity-1 এ যাবে। ফর্মুলা: `head = (head - 1 + capacity) % capacity`
 * - Insert Last: `tail` কে এক ঘর সামনে (ডানদিকে) নিতে হবে। ফর্মুলা: `tail = (tail + 1) % capacity`
 * - Delete Front: `head` কে এক ঘর সামনে নিতে হবে।
 * - Delete Last: `tail` কে এক ঘর পেছনে নিতে হবে।
 * 
 * Time Complexity: O(1) - সব অপারেশনের জন্য।
 * Space Complexity: O(k) - Array এর জন্য।
 */