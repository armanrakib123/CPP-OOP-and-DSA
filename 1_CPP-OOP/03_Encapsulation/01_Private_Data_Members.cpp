#include <iostream>
#include <string>

using namespace std;

class BankVault {
private:
    // প্রাইভেট ডেটা মেম্বার: বাইরের কোড এটি দেখতে বা পরিবর্তন করতে পারবে না।
    string secretVaultCode;

public:
    // কনস্ট্রাক্টর: এটি ক্লাসের ভেতরের মেম্বার হওয়ায় প্রাইভেট ডেটা এক্সেস করতে পারে
    BankVault(string code) {
        secretVaultCode = code; // ক্লাসের ভেতর থেকে ভ্যালু সেট করা সম্পূর্ণ বৈধ
        cout << "[Vault Setup] Vault code is securely configured inside." << endl;
    }

    // পাবলিক মেম্বার ফাংশন: এটি প্রাইভেট ডেটা পড়ে লজিক চেক করছে, কিন্তু ডেটা লিক করছে না
    bool tryUnlock(string inputCode) {
        if (inputCode == secretVaultCode) {
            cout << "Access Granted: Vault Unlocked!" << endl;
            return true;
        } else {
            cout << "Access Denied: Incorrect Code!" << endl;
            return false;
        }
    }
};

int main() {
    cout << "--- Initializing Bank Vault ---" << endl;
    BankVault vault("ALPHA-99");

    // ১. সরাসরি প্রাইভেট ডেটা এক্সেস করার চেষ্টা (অবৈধ)
    // vault.secretVaultCode = "HACKED"; // Error! Cannot access private member
    // string code = vault.secretVaultCode; // Error! Cannot read private member

    // ২. পাবলিক ইন্টারফেস বা মেথডের মাধ্যমে এক্সেস করার চেষ্টা
    cout << "\nAttempt 1: Trying to unlock with 'BETA-22'..." << endl;
    vault.tryUnlock("BETA-22");

    cout << "\nAttempt 2: Trying to unlock with 'ALPHA-99'..." << endl;
    vault.tryUnlock("ALPHA-99");

    return 0;
}






















/**
 * Topic: Private Data Members
 * File: 01_Private_Data_Members.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * Encapsulation (এনক্যাপসুলেশন) হলো অবজেক্ট-ওরিয়েন্টেড প্রোগ্রামিংয়ের অন্যতম প্রধান ভিত্তি।
 * এর মূল লক্ষ্য হলো ক্লাসের ভেতরের সংবেদনশীল ডেটাগুলোকে বাইরের এক্সেস থেকে সুরক্ষিত রাখা।
 * 
 * ১. Private Access Modifier:
 *    - `private:` কি-ওয়ার্ডের নিচে থাকা ভ্যারিয়েবলগুলোকে 'Private Data Members' বলা হয়।
 *    - এগুলোকে ক্লাসের বাইরের কোনো জায়গা (যেমন `main` ফাংশন বা অন্য কোনো ক্লাস) থেকে সরাসরি রিড বা রাইট করা যায় না।
 *    - শুধুমাত্র ওই ক্লাসের নিজস্ব মেম্বার ফাংশনগুলোই এই ডেটা মেম্বারগুলোকে এক্সেস করতে পারে।
 * 
 * ২. ডেটা সিকিউরিটি:
 *    - যেমন একটি ব্যাংকের ভল্টের পাসওয়ার্ড সরাসরি কেউ দেখতে পারে না, তেমনি ক্লাসের সেনসিটিভ ডেটা `private` করে রাখতে হয়।
 */
