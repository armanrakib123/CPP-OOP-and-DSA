#include <iostream>
#include <string>

using namespace std;

class PasswordManager {
private:
    string currentPassword;

public:
    // কনস্ট্রাক্টর
    PasswordManager(string initialPassword) {
        currentPassword = initialPassword;
        cout << "[System] Initial password configured securely." << endl;
    }

    // ভেরিফিকেশন মেথড (এটি পাসওয়ার্ড রিটার্ন করে না, শুধু ট্রু/ফলস দেয়)
    bool verifyPassword(string inputPassword) {
        return (currentPassword == inputPassword);
    }

    // পাসওয়ার্ড পরিবর্তন করার মেথড (Validation + Mutation)
    void changePassword(string oldPassword, string newPassword) {
        // ১. আগে পুরোনো পাসওয়ার্ড ভেরিফাই করা হচ্ছে
        if (currentPassword == oldPassword) {
            
            // ২. নতুন পাসওয়ার্ডের স্ট্রেন্থ বা সাইজ চেক করা হচ্ছে
            if (newPassword.length() >= 6) {
                currentPassword = newPassword;
                cout << "[Success] Password has been changed." << endl;
            } else {
                cout << "[Error] New password must be at least 6 characters long." << endl;
            }
            
        } else {
            cout << "[Security Alert] Incorrect old password! Password change denied." << endl;
        }
    }
};

int main() {
    cout << "--- Setting up Account ---" << endl;
    PasswordManager account("Secret@123");

    // ১. ভুল পাসওয়ার্ড দিয়ে পরিবর্তন করার চেষ্টা
    cout << "\nAttempting to change password with wrong old password..." << endl;
    account.changePassword("Hacker123", "NewSecurePass");

    // ২. সঠিক পুরোনো পাসওয়ার্ড কিন্তু দুর্বল নতুন পাসওয়ার্ড দেওয়া
    cout << "\nAttempting to change with weak new password..." << endl;
    account.changePassword("Secret@123", "123");

    // ৩. সম্পূর্ণ সঠিক প্রক্রিয়ায় পাসওয়ার্ড পরিবর্তন
    cout << "\nAttempting valid password change..." << endl;
    account.changePassword("Secret@123", "SuperSecure#99");

    // ৪. নতুন পাসওয়ার্ড দিয়ে লগইন ভেরিফাই করা
    cout << "\nVerifying login with new password: " 
         << (account.verifyPassword("SuperSecure#99") ? "Login Success" : "Login Failed") << endl;

    return 0;
}


























/**
 * Topic: Password Manager Encapsulation
 * File: 09_Password_Manager.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা দেখব এনক্যাপসুলেশন ব্যবহার করে কীভাবে একটি সিকিউর পাসওয়ার্ড ম্যানেজার তৈরি করা যায়।
 * 
 * সিকিউরিটি লজিক:
 * ১. পাসওয়ার্ড হবে সম্পূর্ণ প্রাইভেট এবং এটি রিড করার কোনো Getter থাকবে না (Write-Only or Verify-Only)।
 * ২. পাসওয়ার্ড পরিবর্তন করার জন্য শুধু নতুন পাসওয়ার্ড দিলে হবে না। 
 *    `changePassword(oldPass, newPass)` মেথডে আগে পুরোনো পাসওয়ার্ড যাচাই (Validate) করা হবে, 
 *    সঠিক হলে তবেই নতুন পাসওয়ার্ড সেট করা হবে।
 */