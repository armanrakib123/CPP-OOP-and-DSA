#include <iostream>

using namespace std;

class Shallow {
public:
    int* dataPtr;

    Shallow(int val) {
        dataPtr = new int(val);
    }

    // কোনো কাস্টম কপি কনস্ট্রাক্টর লিখিনি! 
    // কম্পাইলার নিজে থেকে শ্যালো কপি কনস্ট্রাক্টর তৈরি করে নেবে।

    ~Shallow() {
        // ডেস্ট্রাক্টরে মেমরি ডিলিট করা হচ্ছে
        cout << "[Destructor] Deallocating pointer at: " << dataPtr << endl;
        delete dataPtr; 
    }

    void display() {
        cout << "Address: " << dataPtr << " | Value: " << *dataPtr << endl;
    }
};

void simulateShallowCopy() {
    cout << "Creating obj1..." << endl;
    Shallow obj1(10);
    cout << "obj1: "; obj1.display();

    // শ্যালো কপি করছি (Default compiler copy)
    cout << "\nCreating obj2 using default compiler copy..." << endl;
    Shallow obj2 = obj1;
    cout << "obj2: "; obj2.display();
    // লক্ষ্য করুন: obj1 এবং obj2 দুটিরই মেমরি অ্যাড্রেস হুবহু এক!

    cout << "\nModifying obj2 value to 55..." << endl;
    *(obj2.dataPtr) = 55;
    cout << "obj1 value is now: " << *(obj1.dataPtr) << " (Changed automatically!)" << endl;

    cout << "\nLeaving simulateShallowCopy Scope..." << endl;
    // এখানে অবজেক্ট দুটি ধ্বংস হবে। 
    // ১. প্রথমে obj2 ধ্বংস হবে এবং dataPtr এর মেমরি ডিলিট করবে (সফল)।
    // ২. এরপর obj1 ধ্বংস হতে যাবে এবং একই dataPtr (যা অলরেডি ডিলিট হয়ে গেছে) পুনরায় ডিলিট করার চেষ্টা করবে।
    // ৩. এর ফলে OS 'double free' ডিটেক্ট করবে এবং প্রোগ্রামটি রানটাইম ক্র্যাশ করতে পারে!
}

int main() {
    cout << "--- Main Started ---" << endl;
    simulateShallowCopy();
    cout << "--- Main Ended ---" << endl; 
    // যদি আপনার ওএস ডাবল ফ্রি আটকাতে পারে, তবে এটি ক্র্যাশ মেসেজ দিয়ে বন্ধ হবে।
    return 0;
}





























/**
 * Topic: Shallow Copy Problem (Double-Free Crash Demonstration)
 * File: 17_Shallow_Copy_Problem.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা দেখব C++ এর ডিফল্ট কপি আচরণের বিপজ্জনক দিকটি—যাকে Shallow Copy (অগভীর কপি) বলা হয়।
 * 
 * ১. Shallow Copy কী?
 *    - যখন আমরা কাস্টম কপি কনস্ট্রাক্টর না লিখি, তখন C++ নিজে থেকে যে কপি কনস্ট্রাক্টর দেয়, 
 *      তা শুধুমাত্র ভ্যারিয়েবলগুলোর মান বাইট-বাই-বাইট কপি করে।
 *    - যদি ক্লাসে কোনো পয়েন্টার মেম্বার থাকে (`int* ptr`), তবে শ্যালো কপি পয়েন্টারের মান (অ্যাড্রেস) কপি করে। 
 *      এর ফলে অরিজিনাল এবং কপি অবজেক্ট দুটিই হিপ মেমরির একই মেমরি অ্যাড্রেসকে নির্দেশ করে।
 * 
 * ২. শ্যালো কপির মূল সমস্যাসমূহ (The Problems):
 *    - সাইড এফেক্ট (Side Effects): একটি অবজেক্টের মান পরিবর্তন করলে অন্যটির মানও পরিবর্তিত হয়ে যায়।
 *    - ডাবল-ফ্রি ক্র্যাশ (Double-Free Crash): যখন একটি অবজেক্ট ধ্বংস হয়, সে তার ডেস্ট্রাক্টরে হিপ মেমরি রিলিজ করে দেয়। 
 *      ফলে অপর অবজেক্টের পয়েন্টারটি একটি ড্যাঙ্গলিং পয়েন্টার (Dangling Pointer) হয়ে যায়। 
 *      যখন দ্বিতীয় অবজেক্টটিও ধ্বংস হতে যায়, সে আবার একই মেমরি ডিলিট করতে চেষ্টা করে। 
 *      একই মেমরি দুবার ডিলিট করার চেষ্টার কারণে অপারেটিং সিস্টেম প্রোগ্রামটিকে ক্র্যাশ করায় (Double Free Error)।
 */