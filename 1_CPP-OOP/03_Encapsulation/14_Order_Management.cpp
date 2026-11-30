#include <iostream>
#include <string>

using namespace std;

class Order {
private:
    string orderId;
    string orderStatus; // "Pending", "Shipped", "Delivered"
    double totalAmount;

public:
    Order(string id, double amount) {
        orderId = id;
        totalAmount = amount;
        orderStatus = "Pending"; // ডিফল্ট স্ট্যাটাস
        cout << "[Order Created] ID: " << orderId << " | Amount: $" << totalAmount << endl;
    }

    string getStatus() const {
        return orderStatus;
    }

    // স্টেট মেশিন ট্রানজিশন মেথড (State Machine Transition)
    void shipOrder() {
        if (orderStatus == "Pending") {
            orderStatus = "Shipped";
            cout << "[Success] Order " << orderId << " has been shipped!" << endl;
        } else {
            cout << "[Error] Order is already " << orderStatus << " and cannot be shipped again." << endl;
        }
    }

    void deliverOrder() {
        if (orderStatus == "Shipped") {
            orderStatus = "Delivered";
            cout << "[Success] Order " << orderId << " has been delivered!" << endl;
        } else if (orderStatus == "Pending") {
            cout << "[Error] Order cannot be delivered before shipping!" << endl;
        } else {
            cout << "[Info] Order is already delivered." << endl;
        }
    }

    // অর্ডারের স্ট্যাটাস জোর করে পেছনের দিকে নেওয়ার কোনো মেথড নেই!
};

int main() {
    Order myOrder("ORD-5566", 299.99);
    cout << "Current Status: " << myOrder.getStatus() << endl;

    // ১. ডেলিভার করার চেষ্টা (শিপ হওয়ার আগে)
    cout << "\nAttempting to deliver early..." << endl;
    myOrder.deliverOrder(); // Error দেখাবে

    // ২. শিপ করা
    cout << "\nAttempting to ship..." << endl;
    myOrder.shipOrder();

    // ৩. আবার শিপ করার চেষ্টা
    cout << "\nAttempting to ship again..." << endl;
    myOrder.shipOrder(); // Error দেখাবে

    // ৪. ডেলিভার করা
    cout << "\nAttempting to deliver..." << endl;
    myOrder.deliverOrder();

    cout << "\nFinal Status: " << myOrder.getStatus() << endl;

    return 0;
}
































/**
 * Topic: Order Management (State Machine Encapsulation)
 * File: 14_Order_Management.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা দেখব কীভাবে এনক্যাপসুলেশন একটি স্টেট মেশিন (State Machine) হিসেবে কাজ করে।
 * 
 * রুলস:
 * ১. একটি ই-কমার্স অর্ডারের স্ট্যাটাস (orderStatus) শুধুমাত্র সামনের দিকে এগোতে পারে।
 *    (Pending -> Shipped -> Delivered)
 * ২. যদি স্ট্যাটাস `public` থাকত, তবে যে কেউ "Delivered" অর্ডারকে ভুল করে "Pending" করে দিতে পারত, যা লজিক্যালি ভুল।
 * ৩. আমরা `updateStatus()` নামে একটি বিজনেস লজিক মেথড রাখব যা স্ট্রিক্ট ভ্যালিডেশন করে স্ট্যাটাস আপডেট করবে 
 *    যাতে কখনোই ব্যাকওয়ার্ড ট্রানজিশন (পেছন দিকে যাওয়া) বা ইনভ্যালিড আপডেট না হয়।
 */