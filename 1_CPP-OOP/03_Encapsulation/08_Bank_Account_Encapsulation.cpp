#include <iostream>
#include <string>

using namespace std;

class BankAccount {
private:
    string accountNumber;
    double balance;

public:
    // কনস্ট্রাক্টর: অ্যাকাউন্ট খোলার সময় প্রাথমিক ডিপোজিট
    BankAccount(string accNo, double initialDeposit) {
        accountNumber = accNo;
        if (initialDeposit >= 0) {
            balance = initialDeposit;
        } else {
            balance = 0.0;
            cout << "[Warning] Initial deposit cannot be negative. Set to 0." << endl;
        }
    }

    // Getter: শুধুমাত্র ব্যালেন্স দেখার জন্য
    double getBalance() const {
        return balance;
    }

    // Business Logic Mutator 1: Deposit
    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Successfully deposited $" << amount << ". New Balance: $" << balance << endl;
        } else {
            cout << "[Error] Deposit amount must be positive!" << endl;
        }
    }

    // Business Logic Mutator 2: Withdraw
    void withdraw(double amount) {
        if (amount <= 0) {
            cout << "[Error] Withdrawal amount must be positive!" << endl;
        } else if (amount > balance) {
            cout << "[Error] Insufficient funds! Available Balance: $" << balance << endl;
        } else {
            balance -= amount;
            cout << "Successfully withdrew $" << amount << ". Remaining Balance: $" << balance << endl;
        }
    }
};

int main() {
    cout << "--- Opening New Bank Account ---" << endl;
    BankAccount myAccount("ACC-1001", 500.0);

    // ১. ব্যালেন্স চেক (Getter)
    cout << "Current Balance: $" << myAccount.getBalance() << endl;

    // ২. অবৈধ মান দিয়ে ডিপোজিট বা উইথড্র করার চেষ্টা
    cout << "\n--- Invalid Transactions ---" << endl;
    myAccount.deposit(-100);
    myAccount.withdraw(1000); // ব্যালেন্সের চেয়ে বেশি

    // ৩. বৈধ ট্রানজেকশন
    cout << "\n--- Valid Transactions ---" << endl;
    myAccount.deposit(200.0); // ব্যালেন্স হবে 700
    myAccount.withdraw(150.0); // ব্যালেন্স হবে 550

    // ৪. সরাসরি ব্যালেন্স হ্যাক করার চেষ্টা (কম্পাইলার আটকে দেবে)
    // myAccount.balance = 1000000.0; // Error! 'balance' is private

    return 0;
}























/**
 * Topic: Bank Account Encapsulation (Real-World Example)
 * File: 08_Bank_Account_Encapsulation.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা রিয়েল-ওয়ার্ল্ড এনক্যাপসুলেশনের একটি পারফেক্ট উদাহরণ— 'ব্যাংক অ্যাকাউন্ট' ডিজাইন করব।
 * 
 * এনক্যাপসুলেশন লজিক:
 * ১. `balance` (মূলধন) সব সময় প্রাইভেট থাকবে। বাইরের কেউ সরাসরি `balance = 100000;` করতে পারবে না!
 * ২. ব্যালেন্স পরিবর্তন করার জন্য সাধারণ Setter (যেমন `setBalance()`) দেওয়া হবে না। 
 *    এর বদলে ট্রানজেকশনাল মেথড `deposit()` এবং `withdraw()` দেওয়া হবে।
 * ৩. এই মেথডগুলোর ভেতরে বিজনেস লজিক এবং ভ্যালিডেশন থাকবে:
 *    - ডিপোজিট অ্যামাউন্ট অবশ্যই পজিটিভ হতে হবে।
 *    - উইথড্র করার সময় ব্যালেন্স পর্যাপ্ত আছে কিনা তা চেক করতে হবে।
 */