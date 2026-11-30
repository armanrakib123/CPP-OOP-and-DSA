#include <iostream>
#include <string>

using namespace std;

class Widget {
private:
    // ডিক্লেয়ারেশন অর্ডার: width আগে, height পরে।
    int width;
    int height;
    
    // বাধ্যতামূলক ক্ষেত্র ১: const মেম্বার
    const string id; 
    
    // বাধ্যতামূলক ক্ষেত্র ২: reference মেম্বার (আউটার ভ্যারিয়েবলকে ট্র্যাক করতে)
    int &parentRef; 

public:
    // কনস্ট্রাক্টর ইনিশিয়েলাইজেশন লিস্ট ব্যবহার করছে
    // লক্ষ্য করুন: আমরা ইনিশিয়ালাইজেশন লিস্টে উল্টো করে লিখলেও (height আগে, width পরে) 
    // কম্পাইলার কিন্তু ডিক্লেয়ারেশন অর্ডার অনুযায়ী width আগে ইনিশিয়ালাইজ করবে।
    Widget(int w, int h, string widgetId, int &parentTracker) 
        : height(h), width(w), id(widgetId), parentRef(parentTracker) {
        
        // id = widgetId; // কম্পাইলার এরর দেবে! কারণ const মেম্বারকে কনস্ট্রাক্টর বডিতে অ্যাসাইন করা যায় না।
        cout << "[Widget Constructor] Initialized via list." << endl;
    }

    void display() const {
        cout << "Widget ID: " << id << " | Size: " << width << "x" << height 
             << " | Parent Tracker: " << parentRef << endl;
        cout << "--------------------------------------------------------" << endl;
    }
};

int main() {
    int tracker = 500;

    // অবজেক্ট তৈরি
    Widget w1(100, 200, "W-909", tracker);
    w1.display();

    // রেফারেন্স মেম্বার কাজ করছে কিনা পরীক্ষা করি
    cout << "Modifying parent tracker value..." << endl;
    tracker = 999;
    w1.display(); // parentRef এর ভ্যালুও ৯৯৯ হয়ে যাবে

    return 0;
}


























/**
 * Topic: Member Initialization List
 * File: 11_Initialization_List.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * Member Initialization List হলো কনস্ট্রাক্টর বডির ভেতরে মেম্বারদের অ্যাসাইন করার পরিবর্তে, 
 * কনস্ট্রাক্টর সিগনেচারের ঠিক পরেই মেম্বারদের সরাসরি ইনিশিয়ালাইজ করার C++ স্ট্যান্ডার্ড পদ্ধতি।
 * 
 * সিনট্যাক্স: `ConstructorName(...) : member1(val1), member2(val2) { ... }`
 * 
 * ১. কেন এটি ব্যবহারের পরামর্শ দেওয়া হয় (FAANG Best Practice)?
 *    - পারফরম্যান্স: বডির ভেতরে অ্যাসাইন করলে প্রথমে মেম্বারটির ডিফল্ট কনস্ট্রাক্টর কল হয় এবং পরে তার উপর অ্যাসাইনমেন্ট অপারেটর চলে। 
 *      এতে মেম্বারটি দুইবার ইনিশিয়ালাইজ হয়। মেম্বার ইনিশিয়েলাইজেশন লিস্ট সরাসরি সঠিক কনস্ট্রাক্টর কল করে মাত্র একবারেই কাজ শেষ করে।
 * ২. কোন কোন ক্ষেত্রে এটি বাধ্যতামূলক (Mandatory)?
 *    - Const Member initialization (কনস্ট ভ্যারিয়েবল ডিক্লেয়ার করার সময়ই ইনিশিয়ালাইজ করতে হয়, বডিতে অ্যাসাইন করা যায় না)।
 *    - Reference Member initialization (রেফারেন্স ভ্যারিয়েবলকেও ডিক্লেয়ারেশনের সময় বাইন্ড করতে হয়)।
 * ৩. ট্রিকি ইন্টারভিউ প্রশ্ন (Execution Order Rule):
 *    - ক্লাসের মেম্বাররা ইনিশিয়ালাইজেশন লিস্টের অর্ডারে ইনিশিয়ালাইজ হয় না! তারা ক্লাস ডেফিনিশনে যেভাবে ডিক্লেয়ার 
 *      করা হয়েছিল (Declaration Order), ঠিক সেই অর্ডারে ইনিশিয়ালাইজ হয়।
 */