#include <iostream>
#include <vector>
#include <string>

using namespace std;

class ShoppingCart {
private:
    vector<string> items;
    double totalCost;

    // মোট দাম আপডেট করার প্রাইভেট হেল্পার ফাংশন
    void updateTotal(double price) {
        totalCost += price;
    }

public:
    ShoppingCart() {
        totalCost = 0.0;
    }

    // --- GETTERS ---
    int getItemCount() const {
        return items.size();
    }

    double getTotalCost() const {
        return totalCost;
    }

    // --- BUSINESS LOGIC ---
    // আইটেম যোগ করার মেথড যা স্বয়ংক্রিয়ভাবে বিল আপডেট করে
    void addItem(string itemName, double price) {
        if (price >= 0) {
            items.push_back(itemName);
            updateTotal(price); // অটো-আপডেট
            cout << "Added '" << itemName << "' ($" << price << ") to cart." << endl;
        } else {
            cout << "[Error] Item price cannot be negative!" << endl;
        }
    }

    // কার্টের আইটেম দেখানোর মেথড
    void showCart() const {
        cout << "\n--- Cart Summary ---" << endl;
        for (const string &item : items) {
            cout << "- " << item << endl;
        }
        cout << "Total Items: " << getItemCount() << endl;
        cout << "Total Cost : $" << totalCost << endl;
        cout << "--------------------" << endl;
    }
};

int main() {
    ShoppingCart myCart;

    // ১. আইটেম যোগ করা হচ্ছে
    myCart.addItem("Laptop", 1200.50);
    myCart.addItem("Wireless Mouse", 45.00);
    myCart.addItem("Keyboard", 80.00);

    // ২. অবৈধ আইটেম যোগ করার চেষ্টা
    myCart.addItem("Free Gift Bug", -10.00); // এটি ব্লক হবে

    // ৩. কার্টের সামারি দেখা
    myCart.showCart();

    // ৪. ডেটা হ্যাক করার চেষ্টা (অসম্ভব)
    // myCart.totalCost = 0; // Error! 'totalCost' is private

    return 0;
}

























/**
 * Topic: Shopping Cart Encapsulation (Internal Data Integrity)
 * File: 15_Shopping_Cart.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা দেখব কীভাবে এনক্যাপসুলেশন ব্যবহার করে ডেটা ইন্টিগ্রিটি (Data Integrity) বা তথ্যের 
 * নিখুঁত অবস্থা বজায় রাখা যায়।
 * 
 * রুলস:
 * ১. একটি শপিং কার্টে আইটেমগুলোর একটি লিস্ট (vector) এবং মোট দাম (totalCost) থাকে।
 * ২. যদি এগুলো `public` থাকত, তবে যে কেউ কার্টে আইটেম যোগ না করেই `totalCost` বাড়িয়ে দিতে পারত!
 * ৩. এনক্যাপসুলেশন ব্যবহার করে আমরা `totalCost` কে প্রাইভেট রাখব। 
 * ৪. যখনই `addItem()` মেথড দিয়ে নতুন আইটেম কার্টে ঢোকানো হবে, ভেতরের লজিক স্বয়ংক্রিয়ভাবে `totalCost` 
 *    আপডেট করে নেবে। এতে কার্টের আইটেম এবং মোট দামের মধ্যে সবসময় ১০০% সিংক্রোনাইজেশন বা মিল থাকবে।
 */