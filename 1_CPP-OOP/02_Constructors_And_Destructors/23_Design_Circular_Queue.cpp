#include <iostream>

using namespace std;

class MyCircularQueue {
private:
    int* buffer;
    int headIndex;
    int tailIndex;
    int capacity;
    int currentSize;

public:
    // কনস্ট্রাক্টর: k সাইজের ডাইনামিক অ্যারে মেমরি এলোকেশন
    MyCircularQueue(int k) {
        capacity = k;
        buffer = new int[capacity];
        headIndex = 0;
        tailIndex = -1;
        currentSize = 0;
    }

    // ডেস্ট্রাক্টর: ডাইনামিক অ্যারে রিলিজ
    ~MyCircularQueue() {
        delete[] buffer;
        cout << "[MyCircularQueue Destructor] Ring buffer memory deallocated." << endl;
    }

    // এলিমেন্ট যোগ করা (Enqueue)
    bool enQueue(int value) {
        if (isFull()) return false;

        // চক্রাকার ফর্মুলা অনুযায়ী tailIndex এগিয়ে নেওয়া
        tailIndex = (tailIndex + 1) % capacity;
        buffer[tailIndex] = value;
        currentSize++;
        return true;
    }

    // এলিমেন্ট রিমুভ করা (Dequeue)
    bool deQueue() {
        if (isEmpty()) return false;

        // চক্রাকার ফর্মুলা অনুযায়ী headIndex এগিয়ে নেওয়া
        headIndex = (headIndex + 1) % capacity;
        currentSize--;
        return true;
    }

    // সামনের ভ্যালু রিড
    int Front() {
        if (isEmpty()) return -1;
        return buffer[headIndex];
    }

    // পেছনের ভ্যালু রিড
    int Rear() {
        if (isEmpty()) return -1;
        return buffer[tailIndex];
    }

    // খালি কিনা চেক
    bool isEmpty() {
        return currentSize == 0;
    }

    // পূর্ণ কিনা চেক
    bool isFull() {
        return currentSize == capacity;
    }
};

int main() {
    // ৩ সাইজের সার্কুলার কিউ
    MyCircularQueue* queue = new MyCircularQueue(3);

    cout << "Enqueue 1: " << (queue->enQueue(1) ? "True" : "False") << endl;
    cout << "Enqueue 2: " << (queue->enQueue(2) ? "True" : "False") << endl;
    cout << "Enqueue 3: " << (queue->enQueue(3) ? "True" : "False") << endl;
    
    // কিউ এখন ফুল, তাই ৪ যোগ করতে পারবে না
    cout << "Enqueue 4 (should fail): " << (queue->enQueue(4) ? "True" : "False") << endl;

    cout << "Rear element : " << queue->Rear() << " (Expected: 3)" << endl;
    cout << "Queue Full?  : " << (queue->isFull() ? "Yes" : "No") << endl;

    cout << "\nDequeue element..." << endl;
    queue->deQueue(); // ১ রিমুভ হলো

    cout << "Enqueue 4 (should succeed now): " << (queue->enQueue(4) ? "True" : "False") << endl;
    cout << "Rear element now: " << queue->Rear() << " (Expected: 4)" << endl;

    delete queue; // ডেস্ট্রাক্টর রান হবে
    return 0;
}

































/**
 * Topic: Class Design - LeetCode 622 (Design Circular Queue / Ring Buffer)
 * File: 23_Design_Circular_Queue.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 622 (Design Circular Queue) প্রবলেম। 
 * Circular Queue বা Ring Buffer হলো এমন একটি FIFO ডেটা স্ট্রাকচার যার শেষ পজিশনটি আবার প্রথম পজিশনের সাথে যুক্ত থাকে, 
 * যা চক্রাকারভাবে বাফারের ফাঁকা জায়গাগুলো পুনর্ব্যবহার করতে সাহায্য করে।
 * 
 * ইমপ্লিমেন্টেশন রুলস:
 * ১. কনস্ট্রাক্টরে বাফার সাইজ `k` নিয়ে মেমরি বরাদ্দ করা।
 * ২. `head` এবং `tail` পয়েন্টার বা ইনডেক্স দিয়ে বাফার ট্র্যাকিং করা।
 *    - `head` নির্দেশ করবে প্রথম উপাদানের ইনডেক্স।
 *    - `tail` নির্দেশ করবে শেষ উপাদানের ইনডেক্স।
 * ৩. চক্রাকার ইনডেক্সিং লজিক: `(index + 1) % k`
 * ৪. ডেস্ট্রাক্টর: ডাইনামিক অ্যারে `delete[]` করা।
 */