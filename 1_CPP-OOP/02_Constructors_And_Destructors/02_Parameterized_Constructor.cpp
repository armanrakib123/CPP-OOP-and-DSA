#include <iostream>
#include <string>

using namespace std;

class UserProfile {
public:
    string username;
    int age;
    string country;

    UserProfile(string username, int age, string country) {
        this->username = username; 
        this->age = age;
        this->country = country;
        cout << "[Parameterized Constructor] Created profile for: " << this->username << endl;
    }

    void display() {
        cout << "User: " << username << " | Age: " << age << " | Country: " << country << endl;
        cout << "---------------------------------------------------------" << endl;
    }
};

int main() {
    cout << "Creating user1 profile..." << endl;
    UserProfile user1("tamim_99", 25, "Bangladesh");
    user1.display();

    cout << "Creating user2 profile..." << endl;
    UserProfile user2("cathy_dev", 28, "Canada");
    user2.display();

    return 0;
}






















// ১. Parameterized Constructor: প্যারামিটার হিসেবে মান নিচ্ছে
// লক্ষ্য করুন, প্যারামিটার এবং মেম্বার ভ্যারিয়েবলের নাম একই রাখা হয়েছে।

/**
 * Topic: Parameterized Constructor
 * File: 02_Parameterized_Constructor.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * যখন আমরা চাই যে কোনো অবজেক্ট তৈরি করার সময়ই আমরা কাস্টম মান (custom values) পাস করে সেটিকে ইনিশিয়ালাইজ করব, 
 * তখন Parameterized Constructor ব্যবহার করা হয়।
 * 
 * শেখার বিষয়সমূহ:
 * ১. Parameterized Constructor ডিফাইন ও ব্যবহারের নিয়ম।
 * ২. 'this' pointer: যখন কনস্ট্রাক্টরের প্যারামিটারের নাম এবং ক্লাসের মেম্বার ভ্যারিয়েবলের নাম একই হয়ে যায়, 
 *    তখন কম্পাইলারকে আলাদা করে বোঝাতে ক্লাসের মেম্বার ভ্যারিয়েবলের আগে `this->` ব্যবহার করা হয়। 
 *    যেমন: `this->name = name;` (এখানে প্রথম name টি ক্লাসের ভ্যারিয়েবল এবং ২য় name টি প্যারামিটার)।
 */