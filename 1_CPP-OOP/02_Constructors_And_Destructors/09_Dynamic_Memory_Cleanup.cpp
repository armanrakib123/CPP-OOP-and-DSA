#include <iostream>

using namespace std;

class DynamicArray {
private:
    int* array;
    int size;

public:
    DynamicArray(int s) {
        size = s;
        // ১. new[] দিয়ে ডাইনামিক অ্যারে তৈরি করা হলো
        array = new int[size];
        cout << "[DynamicArray Constructor] Allocated memory for " << size << " integers." << endl;
    }

    // ২. ডেস্ট্রাক্টরে অবশ্যই delete[] ব্যবহার করতে হবে
    ~DynamicArray() {
        cout << "[DynamicArray Destructor] Releasing memory using delete[]..." << endl;
        delete[] array; // ডাইনামিক অ্যারে ডিলিট করার নিয়ম
    }

    void setValue(int index, int val) {
        if (index >= 0 && index < size) {
            array[index] = val;
        }
    }
};

int main() {
    cout << "--- Creating DynamicArray object on stack ---" << endl;
    {
        DynamicArray da(5);
        da.setValue(0, 100);
    } // এখানে da ধ্বংস হবে এবং মেমরি রিলিজ হবে স্বয়ংক্রিয়ভাবে।

    cout << "\n--- Creating DynamicArray object on heap ---" << endl;
    // ৩. হিপে অবজেক্ট তৈরি
    DynamicArray* daPtr = new DynamicArray(10);
    
    // হিপের অবজেক্ট নিজে থেকে ধ্বংস হয় না, একে ম্যানুয়ালি ডিলিট করতে হবে।
    cout << "Manually deleting heap object pointer..." << endl;
    delete daPtr; // এটি DynamicArray এর ডেস্ট্রাক্টর কল করবে, যা পরবর্তীতে internal array ডিলিট করবে।

    return 0;
}



























/**
 * Topic: Dynamic Memory Cleanup (new/delete vs new[]/delete[])
 * File: 09_Dynamic_Memory_Cleanup.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা ডাইনামিক মেমরি ক্লিনআপের সূক্ষ্ম কিন্তু অতি গুরুত্বপূর্ণ বিষয়গুলো শিখব। 
 * C++ এ মেমরি লিক (Memory Leak) হওয়া একটি সাধারণ সমস্যা, যা বড় প্রোডাকশন সিস্টেমে ক্র্যাশ বা পারফরম্যান্স স্লো হওয়ার কারণ।
 * 
 * শেখার বিষয়সমূহ:
 * ১. ডাইনামিক অ্যারে মেমরি এলোকেশন: যখন আমরা `new[]` দিয়ে অ্যারে বরাদ্দ করি, তখন অবশ্যই `delete[]` ব্যবহার করতে হবে। 
 *    শুধুমাত্র `delete` ব্যবহার করলে অবজেক্টগুলোর ডেস্ট্রাক্টর সঠিকভাবে কল হবে না এবং মেমরি লিক হবে (Undefined Behavior)।
 * ২. ডেস্ট্রাক্টরের রোল: ক্লাসের ডাইনামিক মেম্বার ভ্যারিয়েবল ধ্বংস করার দায়িত্ব ডেস্ট্রাক্টরের।
 */