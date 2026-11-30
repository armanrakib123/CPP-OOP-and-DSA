#include <iostream>
#include <string>

using namespace std;

class BankVault {
private:
    // প্রাইভেট ডেটা মেম্বার: বাইরের কোনো কোড সরাসরি এটি পড়তে বা লিখতে পারবে না।
    string goldVaultCode;

    // প্রাইভেট মেম্বার ফাংশন: এটিও ক্লাসের বাইরে থেকে সরাসরি কল করা যাবে না।
    void selfTest() {
        cout << "[Internal Diagnostic] Vault mechanics functioning normally." << endl;
    }

public:
    // পাবলিক কনস্ট্রাক্টর
    BankVault(string code) {
        goldVaultCode = code;
        selfTest(); // প্রাইভেট ফাংশনটি ক্লাসের ভেতরে কল করা হচ্ছে (যা সম্পূর্ণ বৈধ)
    }

    // পাবলিক মেম্বার ফাংশন: এর মাধ্যমে ভল্টের কোড চেক করা যাবে
    bool verifyCode(string inputCode) {
        return goldVaultCode == inputCode;
    }
};

int main() {
    cout << "Initializing bank vault with code 'SECRET-77'..." << endl;
    BankVault vault("SECRET-77");

    // ১. সরাসরি প্রাইভেট ভ্যারিয়েবল এক্সেস করার চেষ্টা (কম্পাইলার এরর দেবে!)
    // vault.goldVaultCode = "HACKED"; // Error: 'goldVaultCode' is private within this context
    // vault.selfTest(); // Error: 'selfTest' is private

    // ২. পাবলিক ইন্টারফেস বা মেথডের মাধ্যমে অ্যাক্সেস (সম্পূর্ণ বৈধ ও নিরাপদ)
    string userAttempt = "WRONG-12";
    cout << "Attempting access with: " << userAttempt << " -> " 
         << (vault.verifyCode(userAttempt) ? "Vault Opened!" : "Access Denied!") << endl;

    userAttempt = "SECRET-77";
    cout << "Attempting access with: " << userAttempt << " -> " 
         << (vault.verifyCode(userAttempt) ? "Vault Opened!" : "Access Denied!") << endl;

    return 0;
}




























/**
 * Topic: Private Access Modifier & Encapsulation Basics
 * File: 01_Private_Access_Modifier.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * Encapsulation (এনক্যাপসুলেশন) হলো অবজেক্ট রিলেটেড ডেটা (Variables) এবং মেথডগুলোকে (Functions) একটি সিঙ্গেল ক্যাপসুল বা ক্লাসের 
 * মধ্যে মুড়িয়ে রাখা এবং বাইরের অবৈধ এক্সেস থেকে সুরক্ষিত রাখা।
 * 
 * ১. C++ এ ৩টি মূল Access Modifiers রয়েছে:
 *    - `public`: ক্লাসের ভেতর এবং বাইর থেকে যেকোনো জায়গা থেকে এক্সেস করা যায়।
 *    - `private`: শুধুমাত্র ক্লাসের নিজস্ব মেম্বার ফাংশন ছাড়া অন্য কোথাও (যেমন- main ফাংশন বা অন্য ক্লাসে) সরাসরি এক্সেস করা যায় না।
 *    - `protected`: ইনহেরিটেন্স বা উত্তরাধিকার সূত্রে প্রাপ্ত চাইল্ড ক্লাসে এক্সেস করা যায় (এটি পরবর্তী মডিউলে বিস্তারিত দেখব)।
 * 
 * ২. ডেটা সিকিউরিটি:
 *    - ক্লাসের ভ্যারিয়েবলগুলোকে `private` রাখা এবং মেথডগুলোকে `public` রাখা হলো এনক্যাপসুলেশনের প্রথম ধাপ।
 */