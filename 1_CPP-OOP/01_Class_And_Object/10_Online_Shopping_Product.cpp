#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

class ShoppingProduct {
public:
    int productCode;
    string name;
    double basePrice; 
    double vatPercentage;

    double getUnitPriceAfterBulkDiscount(int quantity) {
        if (quantity >= 10) {
            return basePrice * 0.90; 
        }
        return basePrice;
    }

    double calculateTotalBill(int quantity) {
        if (quantity <= 0) return 0.0;

        double unitPrice = getUnitPriceAfterBulkDiscount(quantity);
        double itemSubtotal = unitPrice * quantity;
        double taxAmount = itemSubtotal * (vatPercentage / 100.0);
        return itemSubtotal + taxAmount;
    }

    void printReceipt(int quantity) {
        double unitPrice = getUnitPriceAfterBulkDiscount(quantity);
        double subtotal = unitPrice * quantity;
        double tax = subtotal * (vatPercentage / 100.0);
        double total = subtotal + tax;

        cout << "============= INVOICE =============" << endl;
        cout << "Product Code: #" << productCode << endl;
        cout << "Product Name: " << name << endl;
        cout << "Base Price  : $" << basePrice << " / unit" << endl;
        cout << "Quantity    : " << quantity << endl;
        cout << "Unit Price  : $" << unitPrice << " (Bulk Discount Applied: " 
             << (quantity >= 10 ? "Yes" : "No") << ")" << endl;
        cout << "-----------------------------------" << endl;
        cout << "Subtotal    : $" << subtotal << endl;
        cout << "VAT (" << vatPercentage << "%)  : $" << tax << endl;
        cout << "Total Bill  : $" << total << endl;
        cout << "===================================" << endl;
    }
};

int main() {
    ShoppingProduct item;
    item.productCode = 90210;
    item.name = "Wireless Mechanical Keyboard";
    item.basePrice = 120.00;
    item.vatPercentage = 15.0; 

    cout << fixed << setprecision(2);

    cout << "Customer buys 5 units (Retail pricing):" << endl;
    item.printReceipt(5);
    cout << endl;

    cout << "Customer buys 12 units (Wholesale / Bulk pricing):" << endl;
    item.printReceipt(12);

    return 0;
}

























/**
 * Topic: Online Shopping Product (Wholesale & Tax Calculations)
 * File: 10_Online_Shopping_Product.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলটিতে আমরা অনলাইন শপিং প্রোডাক্টের জন্য একটি প্রফেশনাল ক্লাস ডিজাইন করব। 
 * এটি সাধারণ প্রোডাক্ট ক্লাস থেকে একটু উন্নত হবে কারণ এতে:
 * ১. থ্রেশহোল্ড ডিসকাউন্ট (Bulk/Wholesale Discount): ক্রেতা যদি বেশি পরিমাণে পণ্য কেনেন (যেমন ১০ বা তার বেশি), 
 *    তবে প্রাইজ পার ইউনিট কমে যাবে।
 * ২. ভ্যাট/ট্যাক্স হিসাব (VAT/Tax application): মোট বিলের ওপর ট্যাক্স বসানো।
 * 
 * শেখার বিষয়সমূহ:
 * - প্যারামিটারাইজড মেথড ব্যবহার করে ডাইনামিক বিল জেনারেট করা।
 * - বাস্তবভিত্তিক শপিং ক্যালকুলেশন হ্যান্ডেল করা।
 */