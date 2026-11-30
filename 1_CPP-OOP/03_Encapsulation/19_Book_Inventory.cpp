#include <iostream>
#include <string>

using namespace std;

class BookInventory {
private:
    string isbn;
    string title;
    int stockQuantity;
    double price;

public:
    BookInventory(string bookIsbn, string bookTitle, double bookPrice) {
        isbn = bookIsbn;
        title = bookTitle;
        price = bookPrice;
        stockQuantity = 0; // শুরুতে স্টক শূন্য
    }

    // --- GETTERS ---
    string getIsbn() const { return isbn; }
    string getTitle() const { return title; }
    int getStock() const { return stockQuantity; }
    double getPrice() const { return price; }

    // --- INVENTORY MANAGEMENT (Business Logic Mutators) ---
    
    // নতুন স্টক ঢোকানো
    void addStock(int amount) {
        if (amount > 0) {
            stockQuantity += amount;
            cout << "[Restock] Added " << amount << " copies of '" << title << "'. Current Stock: " << stockQuantity << endl;
        } else {
            cout << "[Error] Restock amount must be positive!" << endl;
        }
    }

    // বই বিক্রয় বা ইস্যু করা
    void sellBook(int amount) {
        if (amount <= 0) {
            cout << "[Error] Sale amount must be positive!" << endl;
        } else if (amount > stockQuantity) {
            cout << "[Error] Insufficient stock! Only " << stockQuantity << " copies available." << endl;
        } else {
            stockQuantity -= amount;
            double revenue = amount * price;
            cout << "[Sale Success] Sold " << amount << " copies. Revenue: $" << revenue << endl;
            cout << "Remaining Stock: " << stockQuantity << endl;
        }
    }
};

int main() {
    cout << "--- Initializing Book Inventory ---" << endl;
    BookInventory book1("978-3-16-148410-0", "C++ System Design", 49.99);

    cout << "Book: " << book1.getTitle() << " | Initial Stock: " << book1.getStock() << endl;

    // ১. খালি স্টক থেকে বিক্রির চেষ্টা
    cout << "\nAttempting to sell 2 copies..." << endl;
    book1.sellBook(2);

    // ২. নতুন স্টক অ্যাড করা
    cout << "\nRestocking the inventory..." << endl;
    book1.addStock(10);

    // ৩. ভুল ভ্যালু দিয়ে রিস্টক করার চেষ্টা
    book1.addStock(-5);

    // ৪. সফল বিক্রয়
    cout << "\nAttempting to sell 3 copies..." << endl;
    book1.sellBook(3);

    // ৫. স্টকের বেশি বিক্রি করার চেষ্টা
    cout << "\nAttempting to sell 10 copies..." << endl;
    book1.sellBook(10);

    return 0;
}


































/**
 * Topic: Book Inventory Encapsulation
 * File: 19_Book_Inventory.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা একটি লাইব্রেরি বা বুকস্টোরের 'Book Inventory' সিস্টেম ডিজাইন করব।
 * 
 * রুলস:
 * ১. বইয়ের `isbn` (ইন্টারন্যাশনাল স্ট্যান্ডার্ড বুক নাম্বার) হবে Read-Only।
 * ২. `stockQuantity` সম্পূর্ণ প্রাইভেট থাকবে যাতে কেউ ইচ্ছামতো স্টক ১০০ বা -১০ করে দিতে না পারে।
 * ৩. স্টকে বই ঢোকানোর জন্য `addStock()` এবং বিক্রয় করার জন্য `sellBook()` মেথড থাকবে, 
 *    যা ইনভেন্টরির সঠিকতা (Inventory Integrity) বজায় রাখবে।
 */