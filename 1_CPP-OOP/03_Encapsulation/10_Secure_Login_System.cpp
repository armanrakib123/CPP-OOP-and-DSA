#include <iostream>
#include <string>

using namespace std;

class SecureLogin {
private:
    string validUsername;
    string validPassword;
    int failedAttempts;
    bool isLocked;

public:
    SecureLogin(string user, string pass) {
        validUsername = user;
        validPassword = pass;
        failedAttempts = 0;
        isLocked = false;
    }

    // লগইন মেথড
    bool login(string user, string pass) {
        // ১. প্রথমেই চেক করব অ্যাকাউন্ট লক আছে কিনা
        if (isLocked) {
            cout << "[Blocked] Account is locked due to too many failed attempts! Contact Support." << endl;
            return false;
        }

        // ২. ক্রেডেনশিয়াল চেক
        if (validUsername == user && validPassword == pass) {
            cout << "[Success] Login successful! Welcome, " << validUsername << "." << endl;
            failedAttempts = 0; // সফল হলে কাউন্টার রিসেট
            return true;
        } else {
            // ৩. ভুল হলে ফেইল কাউন্টার বাড়ানো
            failedAttempts++;
            cout << "[Failed] Incorrect credentials. Attempt " << failedAttempts << " of 3." << endl;
            
            // ৪. ৩ বার ভুল হলে অ্যাকাউন্ট লক করা
            if (failedAttempts >= 3) {
                isLocked = true;
                cout << "[Security Alert] Maximum attempts reached. Account Locked!" << endl;
            }
            return false;
        }
    }
};

int main() {
    cout << "--- System Booting ---" << endl;
    SecureLogin sysAdmin("admin", "admin123");

    // হ্যাকার লগইন করার চেষ্টা করছে
    cout << "\nAttempt 1:" << endl;
    sysAdmin.login("admin", "12345");

    cout << "\nAttempt 2:" << endl;
    sysAdmin.login("admin", "qwerty");

    cout << "\nAttempt 3:" << endl;
    sysAdmin.login("admin", "password"); // এই ধাপে অ্যাকাউন্ট লক হয়ে যাবে

    // হ্যাকার যদি এখন সঠিক পাসওয়ার্ডও দেয়, তাও কাজ করবে না!
    cout << "\nAttempt 4 (With Correct Password):" << endl;
    sysAdmin.login("admin", "admin123");

    return 0;
}




























/**
 * Topic: Secure Login System (State Machine Encapsulation)
 * File: 10_Secure_Login_System.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা একটি সিকিউর লগইন সিস্টেম ডিজাইন করব। 
 * 
 * এনক্যাপসুলেশন লজিক:
 * ১. ইউজারনেম, পাসওয়ার্ড, লগইন ফেইল কাউন্টার (Failed Attempts) এবং অ্যাকাউন্ট লক স্ট্যাটাস (Lock Status) 
 *    সবকিছু `private` থাকবে। 
 * ২. ব্যবহারকারী শুধু `login()` মেথড কল করতে পারবে।
 * ৩. যদি ব্যবহারকারী ভুল পাসওয়ার্ড দেয়, ক্লাসের ভেতরের ফেইল কাউন্টারটি স্বয়ংক্রিয়ভাবে বাড়তে থাকবে। 
 *    এটি কেউ বাইরে থেকে টেম্পার (Tamper) বা রিসেট করতে পারবে না!
 * ৪. ভুল চেষ্টার সংখ্যা ৩ বা তার বেশি হলে অ্যাকাউন্টটি লক হয়ে যাবে। 
 * 
 * এই ধরনের স্টেট মেশিন (State Machine) কন্ট্রোল করার জন্যই এনক্যাপসুলেশন এত শক্তিশালী।
 */