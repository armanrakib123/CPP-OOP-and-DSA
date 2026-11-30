#include <iostream>

using namespace std;

class MyCircularDeque {
private:
    int* buffer;
    int headIndex;
    int tailIndex;
    int capacity;
    int currentSize;

public:
    MyCircularDeque(int k) {
        capacity = k;
        buffer = new int[capacity];
        headIndex = 0;
        tailIndex = 0; // অথবা ০ থেকে শুরু করে কন্ডিশনাল হ্যান্ডলিং
        currentSize = 0;
    }

    ~MyCircularDeque() {
        delete[] buffer;
        cout << "[MyCircularDeque Destructor] Deque buffer memory deallocated." << endl;
    }

    // ফ্রন্টে যোগ করা
    bool insertFront(int value) {
        if (isFull()) return false;
        
        // headIndex বাম দিকে সরবে
        headIndex = (headIndex - 1 + capacity) % capacity;
        buffer[headIndex] = value;
        
        // যদি এটি ১ম উপাদান হয়, তবে tailIndex এবং headIndex একই থাকবে
        if (currentSize == 0) {
            tailIndex = headIndex;
        }
        
        currentSize++;
        return true;
    }

    // শেষে যোগ করা
    bool insertLast(int value) {
        if (isFull()) return false;
        
        if (currentSize == 0) {
            buffer[tailIndex] = value;
        } else {
            // tailIndex ডান দিকে সরবে
            tailIndex = (tailIndex + 1) % capacity;
            buffer[tailIndex] = value;
        }
        
        currentSize++;
        return true;
    }

    // ফ্রন্ট থেকে ডিলিট
    bool deleteFront() {
        if (isEmpty()) return false;
        
        headIndex = (headIndex + 1) % capacity;
        currentSize--;
        return true;
    }

    // শেষ থেকে ডিলিট
    bool deleteLast() {
        if (isEmpty()) return false;
        
        tailIndex = (tailIndex - 1 + capacity) % capacity;
        currentSize--;
        return true;
    }

    // ফ্রন্ট ভ্যালু দেখা
    int getFront() {
        if (isEmpty()) return -1;
        return buffer[headIndex];
    }

    // পেছনের ভ্যালু দেখা
    int getRear() {
        if (isEmpty()) return -1;
        return buffer[tailIndex];
    }

    bool isEmpty() {
        return currentSize == 0;
    }

    bool isFull() {
        return currentSize == capacity;
    }
};

int main() {
    MyCircularDeque deque(3);

    cout << "Insert Last 1: " << (deque.insertLast(1) ? "True" : "False") << endl;
    cout << "Insert Last 2: " << (deque.insertLast(2) ? "True" : "False") << endl;
    cout << "Insert Front 3: " << (deque.insertFront(3) ? "True" : "False") << endl; 
    // ডিউটের অবস্থা এখন: [৩, ১, ২] (হেড ৩-এ, টেইল ২-এ)

    cout << "Get Front: " << deque.getFront() << " (Expected: 3)" << endl;
    cout << "Get Rear : " << deque.getRear() << " (Expected: 2)" << endl;

    // ফুল কিউ
    cout << "Insert Front 4 (should fail): " << (deque.insertFront(4) ? "True" : "False") << endl;

    cout << "\nDelete Last..." << endl;
    deque.deleteLast(); // ২ ডিলিট হবে

    cout << "Get Rear now: " << deque.getRear() << " (Expected: 1)" << endl;

    return 0;
}






























/**
 * Topic: Class Design - LeetCode 641 (Design Circular Deque)
 * File: 24_Design_Circular_Deque.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 641 (Design Circular Deque) প্রবলেম।
 * Double-ended Queue বা Deque (ডেক) হলো এমন একটি কিউ যেখানে উভয় দিক (Front এবং Rear) থেকেই উপাদান 
 * যুক্ত ও রিমুভ করা সম্ভব। আমরা এটিকে একটি চক্রাকার অ্যারে ব্যবহার করে ডিজাইন করব।
 * 
 * চক্রাকার ইনডেক্সিং লজিক (Arithmetic):
 * ১. `insertFront(val)`: headIndex এক ঘর পেছাতে হবে। 
 *    সূত্র: `headIndex = (headIndex - 1 + capacity) % capacity`
 * ২. `insertLast(val)`: tailIndex এক ঘর এগোতে হবে। 
 *    সূত্র: `tailIndex = (tailIndex + 1) % capacity`
 * ৩. `deleteFront()`: headIndex এক ঘর এগিয়ে নিতে হবে। 
 *    সূত্র: `headIndex = (headIndex + 1) % capacity`
 * ৪. `deleteLast()`: tailIndex এক ঘর পেছাতে হবে। 
 *    সূত্র: `tailIndex = (tailIndex - 1 + capacity) % capacity`
 */