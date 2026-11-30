#include <iostream>
#include <deque>

using namespace std;

class FrontMiddleBackQueue {
private:
    deque<int> left;
    deque<int> right;

    // ওয়ান-টাইম ব্যালেন্সিং মেথড: নিশ্চিত করে যে left এবং right এর সাইজের পার্থক্য সর্বোচ্চ ১ (right বেশি)
    void balance() {
        if (left.size() > right.size()) {
            right.push_front(left.back());
            left.pop_back();
        } else if (right.size() > left.size() + 1) {
            left.push_back(right.front());
            right.pop_front();
        }
    }

public:
    FrontMiddleBackQueue() {}

    // ১. ফ্রন্টে পুশ
    void pushFront(int val) {
        left.push_front(val);
        balance();
    }

    // ২. মিডলে পুশ
    void pushMiddle(int val) {
        if (left.size() == right.size()) {
            right.push_front(val);
        } else {
            left.push_back(val);
        }
        balance();
    }

    // ৩. ব্যাকে পুশ
    void pushBack(int val) {
        right.push_back(val);
        balance();
    }

    // ৪. ফ্রন্ট থেকে পপ
    int popFront() {
        if (left.empty() && right.empty()) return -1;
        int val;
        if (left.empty()) {
            val = right.front();
            right.pop_front();
        } else {
            val = left.front();
            left.pop_front();
        }
        balance();
        return val;
    }

    // ৫. মিডল থেকে পপ
    int popMiddle() {
        if (left.empty() && right.empty()) return -1;
        int val;
        if (left.size() == right.size()) {
            val = left.back();
            left.pop_back();
        } else {
            val = right.front();
            right.pop_front();
        }
        balance();
        return val;
    }

    // ৬. ব্যাক থেকে পপ
    int popBack() {
        if (left.empty() && right.empty()) return -1;
        int val = right.back();
        right.pop_back();
        balance();
        return val;
    }
};

int main() {
    FrontMiddleBackQueue q;

    cout << "Pushing Front, Middle, Back..." << endl;
    q.pushFront(1);   // [1]
    q.pushBack(2);    // [1, 2]
    q.pushMiddle(3);  // [1, 3, 2]

    cout << "Pop Front : " << q.popFront() << " (Expected: 1)" << endl;  // [3, 2]
    cout << "Pop Middle: " << q.popMiddle() << " (Expected: 3)" << endl; // [2]
    cout << "Pop Back  : " << q.popBack() << " (Expected: 2)" << endl;  // []
    cout << "Pop Front : " << q.popFront() << " (Expected: -1)" << endl; // empty

    return 0;
}


























/**
 * Topic: Class Design - LeetCode 1670 (Design Front Middle Back Queue)
 * File: 25_Design_Front_Middle_Back_Queue.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 1670 (Design Front Middle Back Queue) প্রবলেম।
 * আমাদের এমন একটি কিউ ডিজাইন করতে হবে যা Front, Middle এবং Back—এই ৩টি পজিশনেই পুশ এবং পপ অপারেশন সাপোর্ট করে।
 * 
 * ওয়ান-পাথ বা লিনিয়ার ওয়ান (Vector-based) সলিউশন করলে প্রতি অপারেশনে O(N) টাইম লাগবে (মাঝখানে ইনসার্ট/ডিলিট করার কারণে)।
 * 
 * অপ্টিমাইজড O(1) সলিউশন (Two Deques balancing):
 * - আমরা দুটি ডেক (Deque) ব্যবহার করব: `left` এবং `right`।
 * - ইনভ্যারিয়েন্ট বা রুলস: `right` এর সাইজ সবসময় `left` এর সমান বা সর্বোচ্চ ১ বেশি থাকবে।
 *   অর্থাৎ, `left.size() <= right.size() && right.size() - left.size() <= 1`
 * - এই কন্ডিশন বজায় রাখলে:
 *   - Front এলিমেন্ট থাকবে `left` এর সামনে।
 *   - Back এলিমেন্ট থাকবে `right` এর পেছনে।
 *   - Middle এলিমেন্ট থাকবে `left` এর পেছনে (যদি জোড় সাইজ হয়) অথবা `right` এর সামনে (যদি বিজোড় সাইজ হয়)।
 * - প্রতি অপারেশনের পর আমরা `balance()` মেথড কল করব যা O(1) সময়ে দুই ভাগের ব্যালেন্স ঠিক রাখবে।
 */