#include <iostream>
#include <string>

using namespace std;

class DeviceSpec {
public:
    // ইন-ক্লাস ডিফল্ট ইনিশিয়ালাইজেশন
    const string osType = "Android"; 
    const int maxVolume;

    // কনস্ট্রাক্টর ১: default values ব্যবহার করে
    // osType এর কোনো মান ডিফাইন না করায় এটি ডিফল্ট "Android" রাখবে।
    DeviceSpec() : maxVolume(100) {
        cout << "[Constructor 1] Created spec with default OS." << endl;
    }

    // কনস্ট্রাক্টর ২: কাস্টম মান ব্যবহার করে
    // এখানে osType এর ডিফল্ট "Android" মানটি ওভাররাইড হয়ে "iOS" হবে।
    DeviceSpec(string customOS, int maxVol) : osType(customOS), maxVolume(maxVol) {
        cout << "[Constructor 2] Created spec with custom OS: " << osType << endl;
    }

    void display() const {
        cout << "OS Type   : " << osType << endl;
        cout << "Max Volume: " << maxVolume << endl;
        cout << "------------------------------------------" << endl;
    }
};

int main() {
    // ১. ১ম কনস্ট্রাক্টর টেস্ট (ডিফল্ট OS টাইপ Android ব্যবহার হবে)
    DeviceSpec phone1;
    phone1.display();

    // ২. ২য় কনস্ট্রাক্টর টেস্ট (ডিফল্ট ওভাররাইড করে iOS সেট হবে)
    DeviceSpec phone2("iOS", 80);
    phone2.display();

    return 0;
}
























/**
 * Topic: Const Member Initialization
 * File: 13_Const_Member_Initialization.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * ক্লাসের কোনো মেম্বার ভ্যারিয়েবল যদি `const` হিসেবে ডিক্লেয়ার করা হয়, তবে তার মান অবজেক্টের লাইফটাইমে অপরিবর্তনশীল থাকে।
 * 
 * শেখার বিষয়সমূহ:
 * ১. কেন const মেম্বারকে কনস্ট্রাক্টরের ব্র্যাকেটের/বডির `{}` ভেতর অ্যাসাইন করা যায় না?
 *    - কারণ const ভ্যারিয়েবল যখন জন্ম নেয় (initialize হয়), তখনই তাকে মান দিতে হয়। বডির ভেতর অ্যাসাইন করলে তা আসলে 
 *      ইতিমধ্যেই তৈরি হওয়া ভ্যারিয়েবলের মান পরিবর্তনের চেষ্টা (Assignment) বোঝায়, যা const এর নিয়মের পরিপন্থী।
 * ২. ইনিশিয়ালাইজেশন লিস্টের রোল:
 *    - const মেম্বারকে শুধুমাত্র 'Member Initialization List' দিয়েই ইনিশিয়ালাইজ করা যায়।
 * ৩. ইন-ক্লাস ডিফল্ট ইনিশিয়ালাইজার (In-class default initializer - C++11):
 *    - আমরা চাইলে ক্লাসের ভেতর সরাসরি `const int id = 100;` দিয়ে রাখতে পারি।
 *    - কিন্তু যদি অবজেক্ট তৈরি করার সময় কনস্ট্রাক্টরের ইনিশিয়ালাইজেশন লিস্টে ভিন্ন মান পাস করা হয়, 
 *      তবে সেই ডিফল্ট মানটি ওভাররাইড (Override) হয়ে কনস্ট্রাক্টরের মানটিই সেট হবে।
 */