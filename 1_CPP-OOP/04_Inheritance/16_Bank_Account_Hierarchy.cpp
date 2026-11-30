#include <iostream>
#include <string>

using namespace std;

// লেভেল ১: Base Class
class BankAccount {
protected:
    string accountNumber;
    double balance;

public:
    BankAccount(string accNum, double initialBalance) 
        : accountNumber(accNum), balance(initialBalance) {}

    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Deposited $" << amount << ". New Balance: $" << balance << endl;
        }
    }

    // ভার্চুয়াল মেথড যাতে চাইল্ড ক্লাস এটি ওভাররাইড করতে পারে
    virtual void withdraw(double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            cout << "Withdrew $" << amount << ". New Balance: $" << balance << endl;
        } else {
            cout << "[Error] Insufficient funds!" << endl;
        }
    }

    double getBalance() const {
        return balance;
    }
};

// লেভেল ২: Savings Account (সঞ্চয়ী হিসাব)
class SavingsAccount : public BankAccount {
private:
    double interestRate; // বার্ষিক সুদের হার (যেমন 0.05 মানে 5%)

public:
    SavingsAccount(string accNum, double initialBalance, double rate) 
        : BankAccount(accNum, initialBalance), interestRate(rate) {}

    void addInterest() {
        double interest = balance * interestRate;
        balance += interest;
        cout << "[Savings] Interest of $" << interest << " added. New Balance: $" << balance << endl;
    }
};

// লেভেল ২: Checking Account (চলতি হিসাব)
class CheckingAccount : public BankAccount {
private:
    double transactionFee; // প্রতি ট্রানজেকশনের ফি

public:
    CheckingAccount(string accNum, double initialBalance, double fee) 
        : BankAccount(accNum, initialBalance), transactionFee(fee) {}

    // ওভাররাইডিং মেথড: ব্যালেন্স কাটাকাটির সময় ট্রানজেকশন ফি সহ কাটবে
    void withdraw(double amount) override {
        double totalDeduction = amount + transactionFee;
        if (amount > 0 && totalDeduction <= balance) {
            balance -= totalDeduction;
            cout << "[Checking] Withdrew $" << amount << " (Fee: $" << transactionFee 
                 << "). New Balance: $" << balance << endl;
        } else {
            cout << "[Checking Error] Insufficient funds including transaction fee!" << endl;
        }
    }
};

int main() {
    cout << "--- Bank Account Hierarchy Simulation ---" << endl;

    // সেভিংস অ্যাকাউন্ট টেস্ট
    cout << "\n--- Savings Account ---" << endl;
    SavingsAccount savings("SAV-1122", 1000.0, 0.05); // ৫% সুদ
    savings.deposit(500.0);
    savings.addInterest(); // সুদ যোগ হবে

    // চেকিং অ্যাকাউন্ট টেস্ট
    cout << "\n--- Checking Account ---" << endl;
    CheckingAccount checking("CHK-3344", 500.0, 2.50); // প্রতি উইথড্রয়ালে $২.৫০ ফি
    checking.deposit(200.0);
    checking.withdraw(100.0); // ১০০ ডলারের সাথে ২.৫০ ডলার ফি কাটবে

    return 0;
}






























/**
 * Topic: Bank Account Hierarchy (Domain Modeling)
 * File: 16_Bank_Account_Hierarchy.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * ব্যাংকিং ডোমেইনে 'Bank Account Hierarchy' একটি অত্যন্ত গুরুত্বপূর্ণ সিস্টেম ডিজাইন টপিক।
 * 
 * জেনারেশন লেভেল:
 *              [ BankAccount ] (Base)
 *             /              \
 *      [ SavingsAccount ]   [ CheckingAccount ] (Hierarchical)
 * 
 * রুলস:
 * ১. `BankAccount` এ অ্যাকাউন্ট নাম্বার এবং ব্যালেন্স ট্র্যাক করা হবে।
 * ২. `SavingsAccount` এ সুদের হার (interestRate) থাকবে এবং `addInterest()` মেথড থাকবে।
 * ৩. `CheckingAccount` এ প্রতিটি উত্তোলনে (Withdrawal) নির্দিষ্ট ফি (transactionFee) কাটা হবে।
 */