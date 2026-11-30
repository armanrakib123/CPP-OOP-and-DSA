#include <iostream>
#include <string>

using namespace std;

class PaymentGateway {
private:
    string apiKey;
    bool gatewayOnline;
    int transactionCount;

    // পেমেন্ট প্রসেসিংয়ের প্রাইভেট মেথড (বাইরের কেউ সরাসরি কল করতে পারবে না)
    bool connectToBank(double amount) {
        if (!gatewayOnline) return false;
        // সিমুলেশন: ব্যাংকের সাথে কানেক্ট করে পেমেন্ট ভেরিফাই করা হচ্ছে
        return true; 
    }

public:
    PaymentGateway(string key) {
        apiKey = key;
        gatewayOnline = true; // ডিফল্টভাবে অনলাইন
        transactionCount = 0;
        cout << "[System] Payment Gateway initialized securely." << endl;
    }

    // --- GETTERS ---
    int getTransactionCount() const {
        return transactionCount;
    }

    bool isOnline() const {
        return gatewayOnline;
    }

    // --- ADMIN METHODS (Setters for state) ---
    void setGatewayStatus(bool status) {
        gatewayOnline = status;
        cout << "[Admin] Gateway status changed to: " << (status ? "ONLINE" : "OFFLINE") << endl;
    }

    // --- BUSINESS LOGIC ---
    void processPayment(double amount) {
        cout << "\nProcessing payment of $" << amount << "..." << endl;
        
        if (amount <= 0) {
            cout << "[Error] Invalid payment amount!" << endl;
            return;
        }

        // ব্যাংকের সাথে কানেক্ট করে পেমেন্ট করার চেষ্টা
        if (connectToBank(amount)) {
            transactionCount++; // ট্রানজেকশন সফল হলে কাউন্টার বাড়বে
            cout << "[Success] Payment approved! Total transactions so far: " << transactionCount << endl;
        } else {
            cout << "[Failed] Payment Gateway is currently OFFLINE. Please try again later." << endl;
        }
    }
};

int main() {
    PaymentGateway stripeAPI("sk_test_12345ABCDE");

    // ১. স্বাভাবিক অবস্থায় পেমেন্ট প্রসেস করা
    stripeAPI.processPayment(50.0);
    stripeAPI.processPayment(120.0);

    // ২. কোনো অ্যাডমিন গেটওয়ে অফলাইন করে দিলে
    stripeAPI.setGatewayStatus(false);

    // ৩. অফলাইন অবস্থায় পেমেন্ট প্রসেস করার চেষ্টা
    stripeAPI.processPayment(300.0); // এটি ফেইল করবে

    // ৪. আবার অনলাইন করে পেমেন্ট করা
    stripeAPI.setGatewayStatus(true);
    stripeAPI.processPayment(15.50);

    // ৫. মোট সফল ট্রানজেকশন চেক করা (শুধুমাত্র সফলগুলোই কাউন্ট হবে)
    cout << "\nFinal Successful Transactions: " << stripeAPI.getTransactionCount() << endl;

    return 0;
}


























/**
 * Topic: Payment System Encapsulation
 * File: 16_Payment_System.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা একটি থার্ড-পার্টি পেমেন্ট গেটওয়ে (যেমন- Stripe বা PayPal) সিমুলেশন ডিজাইন করব।
 * 
 * রুলস:
 * ১. `apiKey` এবং `gatewayOnline` স্ট্যাটাস সম্পূর্ণ প্রাইভেট থাকবে। 
 * ২. `transactionCount` (কতগুলো লেনদেন হলো তার হিসাব) প্রাইভেট থাকবে এবং শুধুমাত্র পেমেন্ট সফল হলেই নিজে নিজে বাড়বে।
 * ৩. পেমেন্ট করার জন্য `processPayment()` মেথড কল করা হবে। এই মেথডটি ভেতরে চেক করবে যে গেটওয়ে অনলাইন আছে কিনা। 
 *    অফলাইন থাকলে পেমেন্ট প্রসেস হবে না।
 */