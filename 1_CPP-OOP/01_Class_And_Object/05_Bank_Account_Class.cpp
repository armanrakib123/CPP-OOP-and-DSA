#include <iostream>
#include <string>
using namespace std;

class BankAccount {
public:
    string accountHolder;
    string accountNumber;
    double balance;

    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Successfully deposited: $" << amount << endl;
        } else {
            cout << "Error: Deposit amount must be positive!" << endl;
        }
    }

    void withdraw(double amount) {
        if (amount <= 0) {
            cout << "Error: Withdrawal amount must be positive!" << endl;
        } else if (amount > balance) {
            cout << "Error: Insufficient balance! Transaction declined." << endl;
        } else {
            balance -= amount;
            cout << "Successfully withdrew: $" << amount << endl;
        }
    }

    void checkBalance() {
        cout << "--- Account Statement ---" << endl;
        cout << "Holder : " << accountHolder << endl;
        cout << "Acc No : " << accountNumber << endl;
        cout << "Balance: $" << balance << endl;
        cout << "-------------------------" << endl;
    }
};

int main() {
    BankAccount userAccount;
    userAccount.accountHolder = "Arman Rakib";
    userAccount.accountNumber = "120-456-789";
    userAccount.balance = 500.00;

    userAccount.checkBalance();

    cout << "\nDepositing $250..." << endl;
    userAccount.deposit(250.0);
    userAccount.checkBalance();

    cout << "\nAttempting to deposit -$50..." << endl;
    userAccount.deposit(-50.0);

    cout << "\nWithdrawing $300..." << endl;
    userAccount.withdraw(300.0);
    userAccount.checkBalance();

    cout << "\nAttempting to withdraw $1000..." << endl;
    userAccount.withdraw(1000.0);

    return 0;
}

























/**
 * Topic: Bank Account Class
 * File: 05_Bank_Account_Class.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা একটি Bank Account বা ব্যাংক হিসাবের ক্লাস ডিজাইন করা শিখব।
 * এটি আমাদের শেখাবে কীভাবে ডেটার নিরাপত্তা দিতে হয় এবং ভুল ইনপুটের (যেমন ঋণাত্মক টাকা ডিপোজিট করা বা 
 * অ্যাকাউন্টের চেয়ে বেশি টাকা তোলা) বিরুদ্ধে চেক বসাতে হয়।
 * 
 * শেখার বিষয়সমূহ:
 * ১. কন্ডিশনাল লজিকের মাধ্যমে ভুল ট্রানজেকশন প্রতিরোধ করা।
 * ২. ক্লাসের মেম্বার ভ্যারিয়েবলের মান নিয়মতান্ত্রিক উপায়ে মেম্বার ফাংশন দ্বারা পরিবর্তন করা।
 */