#include <iostream>
#include <string>

using namespace std;

class SecuritySystem {
private:
    string adminPassword; // এটি আমরা Write-Only করতে চাই

public:
    SecuritySystem() {
        adminPassword = "DEFAULT_PASSWORD";
    }

    // --- SETTER ---
    // শুধুমাত্র পাসওয়ার্ড আপডেট করার অপশন দেওয়া হলো
    void setAdminPassword(string newPassword) {
        // ভ্যালিডেশন: পাসওয়ার্ড কমপক্ষে ৬ অক্ষরের হতে হবে
        if (newPassword.length() >= 6) {
            adminPassword = newPassword;
            cout << "Password successfully updated. (New password is hidden)" << endl;
        } else {
            cout << "Error: Password must be at least 6 characters long." << endl;
        }
    }

    // --- INTERNAL LOGIC (No Getter) ---
    // পাসওয়ার্ড পড়ার কোনো Getter নেই (`getAdminPassword()` নেই)।
    // তবে পাসওয়ার্ড সঠিক কিনা তা চেক করার জন্য একটি ফাংশন দেওয়া যেতে পারে।
    bool authenticate(string inputPassword) {
        return (adminPassword == inputPassword);
    }
};

int main() {
    SecuritySystem sys;

    // ১. পাসওয়ার্ড সেট করা হচ্ছে (Write)
    cout << "Setting new password..." << endl;
    sys.setAdminPassword("SecurePass123");

    // ২. পাসওয়ার্ড রিড করার চেষ্টা (অসম্ভব!)
    // string currentPass = sys.getAdminPassword(); // Error! No such function.
    // cout << sys.adminPassword; // Error! Private member.

    // ৩. তবে আমরা লজিকের মাধ্যমে চেক করতে পারি
    cout << "\nAttempting Login with 'WrongPass' -> " 
         << (sys.authenticate("WrongPass") ? "Success" : "Failed") << endl;
         
    cout << "Attempting Login with 'SecurePass123' -> " 
         << (sys.authenticate("SecurePass123") ? "Success" : "Failed") << endl;

    return 0;
}
































/**
 * Topic: Write-Only Property
 * File: 06_Write_Only_Object.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * ক্লাসের কোনো মেম্বার ভ্যারিয়েবলকে যদি আমরা "Write-Only" (শুধুমাত্র লেখার যোগ্য) করতে চাই, 
 * তবে আমরা সেই ভ্যারিয়েবলের জন্য শুধুমাত্র 'Setter' মেথড তৈরি করব, কোনো 'Getter' মেথড রাখব না।
 * 
 * এর ফলে:
 * ১. বাইরের কোড Setter দিয়ে মানটি সেট বা আপডেট করতে পারবে।
 * ২. কিন্তু যেহেতু কোনো Getter নেই, তাই বাইরের কেউ মানটি দেখতে বা রিড করতে পারবে না।
 * 
 * ব্যবহার: সিকিউরিটি সিস্টেম, পাসওয়ার্ড স্টোরেজ বা সেনসিটিভ লগিং সিস্টেমের ক্ষেত্রে এটি ব্যবহৃত হয়, 
 * যেখানে পাসওয়ার্ড দেওয়া যায়, কিন্তু পরবর্তীতে কেউ পাসওয়ার্ডটি কী ছিল তা সরাসরি দেখতে পারে না। 
 * (তারা শুধু ভেরিফাই করতে পারে)।
 */