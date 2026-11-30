#include <iostream>
#include <string>

using namespace std;

class Product {
public:
    int id;
    string name;
    double price;
    int stockQuantity;

    bool isAvailable() {
        return stockQuantity > 0;
    }

    void purchase(int quantityToBuy) {
        if (quantityToBuy <= 0) {
            cout << "Invalid quantity to buy!" << endl;
            return;
        }

        if (!isAvailable()) {
            cout << "Sorry, '" << name << "' is currently OUT OF STOCK." << endl;
            return;
        }

        if (quantityToBuy <= stockQuantity) {
            stockQuantity -= quantityToBuy;
            double totalCost = price * quantityToBuy;
            cout << "Successfully purchased " << quantityToBuy << " units of '" << name << "'." << endl;
            cout << "Total Cost: $" << totalCost << endl;
        } else {
            cout << "Error: Not enough stock! Available stock is only: " << stockQuantity << " units." << endl;
        }
    }

    void restock(int additionalQuantity) {
        if (additionalQuantity > 0) {
            stockQuantity += additionalQuantity;
            cout << "Successfully restocked " << additionalQuantity << " units of '" << name << "'." << endl;
        } else {
            cout << "Invalid restock quantity!" << endl;
        }
    }

    void displayProductDetails() {
        cout << "--------- PRODUCT INFO ---------" << endl;
        cout << "Product ID    : " << id << endl;
        cout << "Product Name  : " << name << endl;
        cout << "Price         : $" << price << endl;
        cout << "Stock Status  : " << (isAvailable() ? to_string(stockQuantity) + " units left" : "OUT OF STOCK") << endl;
        cout << "--------------------------------" << endl;
    }
};

int main() {
    Product phone;
    phone.id = 505;
    phone.name = "Samsung Galaxy S24";
    phone.price = 999.99;
    phone.stockQuantity = 5;

    phone.displayProductDetails();

    cout << "\nAttempting to buy 2 phones..." << endl;
    phone.purchase(2);
    phone.displayProductDetails();

    cout << "\nAttempting to buy 4 phones (Available: 3)..." << endl;
    phone.purchase(4);

    cout << "\nAttempting to buy 3 phones..." << endl;
    phone.purchase(3);
    phone.displayProductDetails();

    cout << "\nAttempting to buy 1 phone (Out of Stock)..." << endl;
    phone.purchase(1);

    cout << "\nRestocking 10 phones..." << endl;
    phone.restock(10);
    phone.displayProductDetails();

    return 0;
}






















/**
 * Topic: Product Inventory Management
 * File: 08_Product_Class.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা একটি Product বা পণ্যের ক্লাস ডিজাইন করব, যা সাধারণত E-commerce ওয়েবসাইটে ব্যবহৃত হয়।
 * এখানে আমরা স্টক (Stock) বা ইনভেন্টরি ম্যানেজমেন্টের লজিক ইমপ্লিমেন্ট করব।
 * 
 * শেখার বিষয়সমূহ:
 * ১. পণ্য স্টকে আছে কিনা (isAvailable) তা চেক করা।
 * ২. কোনো পণ্য কেনা হলে স্টক কমানো (reduceStock) এবং স্টক শেষ হয়ে গেলে বিক্রয় বন্ধ করা।
 * ৩. নতুন স্টক রি-স্টক (restock) করার মেথড।
 */