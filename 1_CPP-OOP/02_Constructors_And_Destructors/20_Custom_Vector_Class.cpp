#include <iostream>
#include <stdexcept>

using namespace std;

class CustomVector {
private:
    int* arr;
    int capacity;
    int currentSize;

    // মেমরি দ্বিগুণ করার প্রাইভেট মেথড
    void reallocate() {
        capacity = (capacity == 0) ? 1 : capacity * 2; // ক্যাপাসিটি দ্বিগুণ করা হলো
        int* temp = new int[capacity];

        // পুরনো ডেটা নতুন অ্যারেতে কপি
        for (int i = 0; i < currentSize; i++) {
            temp[i] = arr[i];
        }

        // পুরনো মেমরি ডিলিট
        delete[] arr;
        arr = temp;
        cout << "[CustomVector] Resized: Capacity doubled to " << capacity << endl;
    }

public:
    // ১. ডিফল্ট কনস্ট্রাক্টর
    CustomVector() {
        arr = nullptr;
        capacity = 0;
        currentSize = 0;
    }

    // ২. ডেস্ট্রাক্টর (Rule of Five)
    ~CustomVector() {
        delete[] arr;
    }

    // ৩. কপি কনস্ট্রাক্টর (Rule of Five - Deep Copy)
    CustomVector(const CustomVector &other) {
        capacity = other.capacity;
        currentSize = other.currentSize;
        arr = new int[capacity];
        for (int i = 0; i < currentSize; i++) {
            arr[i] = other.arr[i];
        }
        cout << "[CustomVector] Deep Copy Constructor Called." << endl;
    }

    // ৪. মুভ কনস্ট্রাক্টর (Rule of Five - Resource Theft)
    CustomVector(CustomVector &&other) noexcept {
        capacity = other.capacity;
        currentSize = other.currentSize;
        arr = other.arr;

        other.arr = nullptr;
        other.capacity = 0;
        other.currentSize = 0;
        cout << "[CustomVector] Move Constructor Called (Resource Stolen)." << endl;
    }

    // ৫. পুশ ব্যাক (Push Back - উপাদান যোগ করা)
    void push_back(int val) {
        if (currentSize == capacity) {
            reallocate(); // ক্যাপাসিটি শেষ হলে ডাবলিং রি-এলোকেশন
        }
        arr[currentSize] = val;
        currentSize++;
    }

    // ৬. পপ ব্যাক (Pop Back - শেষের উপাদান ডিলিট)
    void pop_back() {
        if (currentSize > 0) {
            currentSize--; // শেষ ইনডেক্স কমিয়ে দিলেই সেটি আন-অফিসিয়াল ডিলিট হয়ে গেল
        } else {
            cout << "Vector is already empty!" << endl;
        }
    }

    // ৭. গেট মেথড (ইনডেক্সিং)
    int get(int index) const {
        if (index >= 0 && index < currentSize) {
            return arr[index];
        }
        throw out_of_range("Index out of bounds!");
    }

    int getSize() const {
        return currentSize;
    }

    int getCapacity() const {
        return capacity;
    }
};

int main() {
    CustomVector vec;

    // ১. পুশ ব্যাক ও ডাইনামিক ক্যাপাসিটি চেঞ্জ টেস্ট
    cout << "Pushing elements 10, 20, 30..." << endl;
    vec.push_back(10); // ক্যাপাসিটি হবে ১
    vec.push_back(20); // ক্যাপাসিটি হবে ২
    vec.push_back(30); // ক্যাপাসিটি হবে ৪

    cout << "\nVector size: " << vec.getSize() << " | Capacity: " << vec.getCapacity() << endl;

    // ২. ট্রাভার্সাল টেস্ট
    cout << "Elements in Vector: ";
    for (int i = 0; i < vec.getSize(); i++) {
        cout << vec.get(i) << " ";
    }
    cout << endl;

    // ৩. পপ ব্যাক টেস্ট
    cout << "\nPopping last element..." << endl;
    vec.pop_back();
    cout << "Vector size after pop: " << vec.getSize() << endl;

    // ৪. কপি কনস্ট্রাক্টর টেস্ট
    cout << "\nCreating vecCopy from vec..." << endl;
    CustomVector vecCopy = vec;
    cout << "vecCopy Element 0: " << vecCopy.get(0) << endl;

    return 0;
}





























/**
 * Topic: Custom Vector Class (Dynamic Array Implementation)
 * File: 20_Custom_Vector_Class.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি একটি উচ্চমানের FAANG ইন্টারভিউ প্রবলেম (Design Custom Vector)। 
 * ইন্টারভিউতে প্রায়ই জিজ্ঞেস করা হয় `std::vector` বা ডাইনামিক অ্যারে পর্দার অন্তরালে কীভাবে মেমরি রি-এলোকেট করে এবং সাইজ বাড়ায়।
 * 
 * ইমপ্লিমেন্টেশন রুলস:
 * ১. প্রোপার্টিজ:
 *    - `data`: হিপ মেমরি পয়েন্টার যা অ্যারে হোল্ড করে।
 *    - `capacity`: ভেক্টরটিতে সর্বোচ্চ কতটি উপাদান রাখা যাবে (মেমরি সাইজ)।
 *    - `size`: বর্তমানে কতটি উপাদান ভেক্টরের ভেতরে আছে।
 * ২. ডাইনামিক গ্রোথ (Dynamic Resizing): 
 *    - যখন `size == capacity` হয়ে যায়, তখন আমরা মেমরি ক্যাপাসিটি দ্বিগুণ (Double) করি। 
 *      এজন্য নতুন দ্বিগুণ সাইজের একটি অ্যারে তৈরি করি, আগের ডেটা সেখানে কপি করি, আগের মেমরি ডিলিট করি এবং 
 *      নতুন মেমরি পয়েন্টারটি সেট করি।
 * ৩. Rule of Five: কন্টেইনার ক্লাস হওয়ায় আমরা এর কপি কনস্ট্রাক্টর, মুভ কনস্ট্রাক্টর ও ডেস্ট্রাক্টর সঠিকভাবে ইমপ্লিমেন্ট করেছি।
 */