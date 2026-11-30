#include <iostream>

using namespace std;

// ১. এটি একটি কাস্টম স্মার্ট পয়েন্টার বা RAII র‍্যাপার ক্লাস
class RAIntPointer {
private:
    int* ptr; // ডাইনামিক ইন্টিজার পয়েন্টার

public:
    // কনস্ট্রাক্টরে মেমরি এলোকেশন (Acquisition)
    RAIntPointer(int* p = nullptr) {
        ptr = p;
        cout << "[RAII] Resource Acquired. Pointing to heap memory at: " << ptr << endl;
    }

    // ডেস্ট্রাক্টরে মেমরি রিলিজ (Automatic Cleanup)
    ~RAIntPointer() {
        cout << "[RAII] Resource Released. Deallocating heap memory at: " << ptr << endl;
        delete ptr; // স্বয়ংক্রিয়ভাবে ডিলিট
    }

    // Dereference অপারেটর ওভারলোডিং (যাতে সাধারণ পয়েন্টারের মতো ব্যবহার করা যায়)
    int& operator*() {
        return *ptr;
    }
};

void runRAIIDemo() {
    cout << "\n--- Entering runRAIIDemo Scope ---" << endl;
    
    // ২. হিপ মেমরিতে ইন্টিজার বরাদ্দ করে RAII অবজেক্টে পাস করা হলো।
    // অবজেক্টটি স্ট্যাকে (Stack) তৈরি হয়েছে।
    RAIntPointer myRawInt(new int(42)); 

    // ৩. Dereference অপারেটর দিয়ে মান পরিবর্তন ও ব্যবহার
    cout << "Value inside heap memory: " << *myRawInt << endl;

    cout << "--- Leaving runRAIIDemo Scope ---" << endl;
    // এখানে কোনো ম্যানুয়াল delete myRawInt বা delete ptr লেখার দরকার নেই। 
    // myRawInt অবজেক্টটি স্ট্যাক থেকে মুছে যাওয়ার সাথে সাথে তার ডেস্ট্রাক্টর কল হবে এবং মেমরি খালি হয়ে যাবে।
}

int main() {
    cout << "--- Main Started ---" << endl;
    runRAIIDemo();
    cout << "--- Main Ended ---" << endl;
    return 0;
}



























/**
 * Topic: RAII (Resource Acquisition Is Initialization)
 * File: 08_RAII_Example.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * RAII (Resource Acquisition Is Initialization) হলো C++ এর সবচেয়ে গুরুত্বপূর্ণ ডিজাইন প্যাটার্ন 
 * যা মেমরি লিক এবং রিসোর্স লিক এড়াতে ব্যবহৃত হয়। এটি FAANG কোডিং স্ট্যান্ডার্ডের একটি মূল ভিত্তি।
 * 
 * RAII এর মূল ধারণা:
 * ১. রিসোর্স একুইজিশন (Resource Acquisition): যখন একটি অবজেক্ট তৈরি হয় (কনস্ট্রাক্টর রান করে), 
 *    তখন সে তার প্রয়োজনীয় রিসোর্সটি (যেমন- হিপ মেমরি, ফাইল হ্যান্ডেল, ডেটাবেস কানেকশন) নিজের দখলে নেয়।
 * ২. রিলিজ (Release): যখন অবজেক্টটি ব্লক বা স্কোপের বাইরে চলে যায় এবং ধ্বংস হয় (ডেস্ট্রাক্টর রান করে), 
 *    তখন সে স্বয়ংক্রিয়ভাবে রিসোর্সটি ছেড়ে দেয় (যেমন- ডিলিট করে দেয় বা কানেকশন ক্লোজ করে)।
 * ৩. সুবিধা: এর ফলে প্রোগ্রামের কোথাও কোনো এক্সেপশন (Exception) ঘটলেও C++ গ্যারান্টি দেয় যে 
 *    স্ট্যাক আনওয়াইন্ডিং এর মাধ্যমে ডেস্ট্রাক্টর কল হবেই, ফলে রিসোর্স লিক হওয়ার কোনো সুযোগ থাকে না। 
 *    (ম্যানুয়ালি delete করার দরকার পড়ে না)।
 */