#include <iostream>
#include <string>

using namespace std;

class Task {
private:
    int taskId;
    string taskName;

public:
    // কনস্ট্রাক্টর ১: Default Constructor (অ্যারের বাকি ফাঁকা ঘরগুলোর জন্য কম্পাইলার এটি কল করবে)
    Task() {
        taskId = 0;
        taskName = "Default Task";
        cout << "[Constructor] Task #" << taskId << " (" << taskName << ") created." << endl;
    }

    // কনস্ট্রাক্টর ২: Parameterized Constructor
    Task(int id, string name) {
        taskId = id;
        taskName = name;
        cout << "[Constructor] Task #" << taskId << " (" << taskName << ") created." << endl;
    }

    // ডেস্ট্রাক্টর
    ~Task() {
        cout << "[Destructor] Task #" << taskId << " (" << taskName << ") destroyed." << endl;
    }
};

int main() {
    cout << "--- Creating Task Array of Size 3 ---" << endl;
    
    // অবজেক্ট অ্যারে ইনিশিয়ালাইজেশন: 
    // ১ম ও ২য় উপাদান কাস্টম কনস্ট্রাক্টর দিয়ে, ৩য় উপাদানটি ডিফল্ট কনস্ট্রাক্টর দিয়ে তৈরি হবে।
    Task taskList[3] = {
        Task(101, "Database Backup"),
        Task(102, "Sync Assets")
        // ৩য় ঘরটি ফাঁকা রাখায় স্বয়ংক্রিয়ভাবে Default Constructor কল হবে।
    };

    cout << "\n--- Array Scope Ending Now ---" << endl;
    return 0; 
    // প্রোগ্রাম শেষ হওয়ার সময় taskList ধ্বংস হবে। 
    // লক্ষ্য করুন আউটপুটে: ৩য় টাস্কটি আগে ডিলিট হবে, তারপর ২য়, এবং সবার শেষে ১ম টাস্কটি ডিলিট হবে (Reverse Order)।
}



























/**
 * Topic: Object Array with Constructors & Destructors Order
 * File: 10_Object_Array_With_Constructors.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা দেখব কীভাবে একটি অবজেক্ট অ্যারে তৈরি করার সময় কাস্টম কনস্ট্রাক্টর ইনিশিয়ালাইজ করতে হয়। 
 * একই সাথে আমরা শিখব অ্যারে অবজেক্টগুলোর তৈরি ও ধ্বংস হওয়ার সূক্ষ্ম সিকোয়েন্স (order of execution)।
 * 
 * অত্যন্ত গুরুত্বপূর্ণ ইন্টারভিউ প্রশ্ন (Top FAANG Concept):
 * - যখন আমরা একটি অবজেক্ট অ্যারে তৈরি করি:
 *   ১. কনস্ট্রাক্টরগুলো ইনডেক্স ০ থেকে শুরু করে শেষ ইনডেক্স পর্যন্ত ক্রমানুসারে (Forward Order: 0, 1, 2...) কল হয়।
 *   ২. ডেস্ট্রাক্টরগুলো ঠিক তার উল্টো ক্রমে অর্থাৎ শেষ ইনডেক্স থেকে শুরু করে ইনডেক্স ০ পর্যন্ত (Reverse LIFO Order: ...2, 1, 0) কল হয়।
 * - অ্যারেতে কাস্টম প্যারামিটার ইনিশিয়ালাইজ করতে `{}` (Initializer list) ব্র্যাকেট ব্যবহার করা হয়।
 */
