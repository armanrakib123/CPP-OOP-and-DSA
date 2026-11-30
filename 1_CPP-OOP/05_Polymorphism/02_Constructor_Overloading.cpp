#include <iostream>
#include <string>

using namespace std;

class User {
private:
    int id;
    string name;
    string role;

public:
    // ১. Default Constructor (কোনো প্যারামিটার নেই)
    User() {
        id = 0;
        name = "Guest";
        role = "Viewer";
        cout << "[Default Constructor] Guest user created." << endl;
    }

    // ২. Parameterized Constructor (১টি প্যারামিটার)
    User(string n) {
        id = -1;
        name = n;
        role = "Standard";
        cout << "[Single-Param Constructor] Standard user " << name << " created." << endl;
    }

    // ৩. Parameterized Constructor (৩টি প্যারামিটার)
    User(int userId, string userName, string userRole) {
        id = userId;
        name = userName;
        role = userRole;
        cout << "[Multi-Param Constructor] Full profile user " << name << " created." << endl;
    }

    void displayInfo() {
        cout << "Profile -> ID: " << id << " | Name: " << name << " | Role: " << role << endl << endl;
    }
};

int main() {
    cout << "--- Constructor Overloading Example ---" << endl;

    // ১. ডিফল্ট কনস্ট্রাক্টর কল
    User guest;
    guest.displayInfo();

    // ২. সিঙ্গেল প্যারামিটার কনস্ট্রাক্টর কল
    User member("Siam");
    member.displayInfo();

    // ৩. ফুল প্রোফাইল কনস্ট্রাক্টর কল
    User admin(1001, "Karim", "Administrator");
    admin.displayInfo();

    return 0;
}





























/**
 * Topic: Constructor Overloading (Compile-Time Polymorphism)
 * File: 02_Constructor_Overloading.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * ফাংশনের মতো ক্লাসের Constructor-ও ওভারলোড করা যায়। এটিও কম্পাইল-টাইম পলিমরফিজম।
 * 
 * সুবিধা:
 * - অবজেক্ট তৈরি করার সময় ইউজারের রিকোয়ারমেন্ট অনুযায়ী ভিন্ন ভিন্ন ডাটা দিয়ে ইনিশিয়ালাইজ করার ফ্লেক্সিবিলিটি পাওয়া যায়।
 * - যেমন: আমরা প্যারামিটার ছাড়া অবজেক্ট বানাতে পারি, অথবা আইডিসহ নাম দিয়ে বানাতে পারি।
 */