#include <iostream>
#include <string>

using namespace std;

// ১. Abstract Interface (যা ক্লায়েন্ট দেখতে পায়)
class IBankAccount {
public:
    virtual void deposit(double amount) = 0;
    virtual void withdraw(double amount) = 0;
    virtual void showBalance() const = 0;
    virtual ~IBankAccount() {}
};

// ২. Concrete Implementation (ভেতরের জটিল লজিক)
class SavingsAccount : public IBankAccount {
private:
    double balance;
    double minBalanceLimit;

public:
    SavingsAccount(double initialBalance) : balance(initialBalance), minBalanceLimit(500.0) {}

    void deposit(double amount) override {
        if (amount > 0) {
            balance += amount;
            cout << "[Savings] Deposited $" << amount << " successfully." << endl;
        }
    }

    void withdraw(double amount) override {
        // ভেতরের হিডেন লজিক: মিনিমাম ব্যালেন্স চেক
        if (balance - amount >= minBalanceLimit) {
            balance -= amount;
            cout << "[Savings] Withdrew $" << amount << " successfully." << endl;
        } else {
            cout << "[Savings] Withdrawal failed! Minimum balance of $500 must be maintained." << endl;
        }
    }

    void showBalance() const override {
        cout << "[Savings] Current Balance: $" << balance << endl;
    }
};

class CheckingAccount : public IBankAccount {
private:
    double balance;
    double transactionFee;

public:
    CheckingAccount(double initialBalance) : balance(initialBalance), transactionFee(2.50) {}

    void deposit(double amount) override {
        if (amount > 0) {
            balance += amount;
            cout << "[Checking] Deposited $" << amount << " successfully." << endl;
        }
    }

    void withdraw(double amount) override {
        // ভেতরের হিডেন লজিক: ট্রান্সাকশন ফি কাটা
        if (balance >= (amount + transactionFee)) {
            balance -= (amount + transactionFee);
            cout << "[Checking] Withdrew $" << amount << " (Fee: $" << transactionFee << " deducted)." << endl;
        } else {
            cout << "[Checking] Insufficient funds to cover withdrawal and fee." << endl;
        }
    }

    void showBalance() const override {
        cout << "[Checking] Current Balance: $" << balance << endl;
    }
};

int main() {
    cout << "--- Abstract Banking System ---" << endl;

    // ক্লায়েন্ট জানে শুধু IBankAccount এর কথা
    IBankAccount* mySavings = new SavingsAccount(1000.0);
    IBankAccount* myChecking = new CheckingAccount(1000.0);

    cout << "\n--- Savings Account Operations ---" << endl;
    mySavings->withdraw(200.0); // সফল হবে (১০০০ - ২০০ = ৮০০, যা ৫০০ এর চেয়ে বড়)
    mySavings->withdraw(400.0); // ফেইল হবে (৮০০ - ৪০০ = ৪০০, যা ৫০০ এর চেয়ে ছোট)
    mySavings->showBalance();

    cout << "\n--- Checking Account Operations ---" << endl;
    myChecking->withdraw(200.0); // সফল হবে (২০০ + ২.৫০ = ২০২.৫০ কাটা যাবে)
    myChecking->showBalance();

    delete mySavings;
    delete myChecking;

    return 0;
}
























/**
 * Topic: Abstract Bank System (Real-World Abstraction)
 * File: 03_Abstract_Bank_System.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * ব্যাংকিং সিস্টেমে ইউজার শুধুমাত্র টাকা ডিপোজিট করে বা তোলে, কিন্তু ব্যাংকের ভেতরের লজিক 
 * (যেমন লিমিট চেক করা, ফি কাটা, ইন্টারেস্ট যোগ করা) ইউজারের কাছে হাইড করা থাকে। 
 * এটিই হলো ব্যাংকিং অ্যাবস্ট্রাকশন।
 * 
 * আর্কিটেকচার:
 * ১. Base Class `IBankAccount`: একটি অ্যাবস্ট্রাক্ট ইন্টারফেস যা ইউজারের জন্য শুধুমাত্র 
 *    প্রয়োজনীয় মেথডগুলো (deposit, withdraw) প্রোভাইড করে।
 * ২. Derived Classes (`SavingsAccount`, `CheckingAccount`): ভেতরে নিজস্ব ব্যাংকিং লজিক 
 *    বাস্তবায়ন করে, যা ক্লায়েন্টের জানার প্রয়োজন নেই।
 */