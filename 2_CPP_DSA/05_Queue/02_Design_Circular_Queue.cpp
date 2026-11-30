#include <iostream>
#include <vector>

using namespace std;


class MyCircularQueue {
private:
    vector<int> q;
    int head, tail, count, capacity;

public:
    MyCircularQueue(int k) {
        capacity = k;
        q.assign(k, 0); // k সাইজের Array 0 দিয়ে ইনিশিয়ালাইজ করা
        head = 0;
        tail = -1; // এখনো কোনো ডেটা নেই তাই -1
        count = 0; // বর্তমানে কতগুলো এলিমেন্ট আছে
    }
    
    bool enQueue(int value) {
        if (isFull()) return false;
        
        // Circular ইনক্রিমেন্ট
        tail = (tail + 1) % capacity;
        q[tail] = value;
        count++;
        return true;
    }
    
    bool deQueue() {
        if (isEmpty()) return false;
        
        // Circular ইনক্রিমেন্ট
        head = (head + 1) % capacity;
        count--;
        return true;
    }
    
    int Front() {
        if (isEmpty()) return -1;
        return q[head];
    }
    
    int Rear() {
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
    MyCircularQueue* obj = new MyCircularQueue(3);
    cout << "enQueue 1: " << obj->enQueue(1) << endl; // Output: 1 (True)
    cout << "enQueue 2: " << obj->enQueue(2) << endl; // Output: 1 (True)
    cout << "enQueue 3: " << obj->enQueue(3) << endl; // Output: 1 (True)
    cout << "enQueue 4: " << obj->enQueue(4) << endl; // Output: 0 (False, queue is full)
    cout << "Rear: " << obj->Rear() << endl;          // Output: 3
    cout << "isFull: " << obj->isFull() << endl;      // Output: 1 (True)
    cout << "deQueue: " << obj->deQueue() << endl;    // Output: 1 (True)
    cout << "enQueue 4: " << obj->enQueue(4) << endl; // Output: 1 (True)
    cout << "Rear: " << obj->Rear() << endl;          // Output: 4
    
    delete obj;
    return 0;
}





















/*
 * Problem: 622. Design Circular Queue (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * Circular Queue (বা Ring Buffer) হলো এমন একটি Queue যেখানে Array এর শেষ প্রান্ত আবার শুরুর প্রান্তের সাথে যুক্ত থাকে।
 * এর ফলে Array এর সাইজ ফিক্সড থাকলেও আমরা আগের ডিলিট হওয়া (Pop) জায়গাগুলো আবার ব্যবহার করতে পারি।
 * 
 * Optimal Approach (Using Array and Two Pointers):
 * আমরা একটি ফিক্সড সাইজের Array নেব। 
 * সাথে দুটি পয়েন্টার রাখব: 
 * - `head`: Queue এর শুরুর ইনডেক্স (যেখান থেকে ডেটা ডিলিট বা Dequeue হবে)।
 * - `tail`: Queue এর শেষের ইনডেক্স (যেখানে নতুন ডেটা যুক্ত বা Enqueue হবে)।
 * Circular রোটেশন বোঝানোর জন্য আমরা মডুলো (Modulo, `%`) অপারেটর ব্যবহার করব। 
 * যেমন: পরবর্তী ইনডেক্স = (current + 1) % capacity.
 * 
 * Time Complexity: O(1) - প্রতিটি ফাংশনের জন্য।
 * Space Complexity: O(k) - ফিক্সড সাইজ Array এর জন্য।
 */