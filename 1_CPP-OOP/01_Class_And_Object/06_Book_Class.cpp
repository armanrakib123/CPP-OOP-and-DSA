#include <iostream>
#include <string>

using namespace std;

class Book {
public:
    string title;
    string author;
    string isbn;
    int pages;
    double price;

    bool isThickBook() {
        return pages > 500;
    }

    void applyDiscount(double discountPercentage) {
        if (discountPercentage > 0 && discountPercentage <= 100) {
            double discountAmount = price * (discountPercentage / 100.0);
            price -= discountAmount;
            cout << "Discount of " << discountPercentage << "% applied to '" << title << "'." << endl;
        } else {
            cout << "Invalid discount percentage!" << endl;
        }
    }

    void displayBookInfo() {
        cout << "============= BOOK INFO =============" << endl;
        cout << "Title       : " << title << endl;
        cout << "Author      : " << author << endl;
        cout << "ISBN        : " << isbn << endl;
        cout << "Pages       : " << pages << " pages" << endl;
        cout << "Price       : $" << price << endl;
        cout << "Thick Book? : " << (isThickBook() ? "Yes" : "No") << endl;
        cout << "=====================================" << endl;
    }
};

int main() {
    Book book1;
    book1.title = "Introduction to Algorithms (CLRS)";
    book1.author = "Thomas H. Cormen";
    book1.isbn = "978-0262033848";
    book1.pages = 1292; 
    book1.price = 85.00;

    book1.displayBookInfo();

    cout << "\nApplying 15% discount on the book..." << endl;
    book1.applyDiscount(15.0);

    cout << "\nAfter Discount Info:" << endl;
    book1.displayBookInfo();

    return 0;
}
































/**
 * Topic: Book Class
 * এই ফাইলে আমরা একটি Book বা বইয়ের ক্লাস তৈরি করা দেখব।
 * এখানে আমরা মেম্বার ভ্যারিয়েবলের ওপর ভিত্তি করে কন্ডিশনাল চেকিং এবং ডিসকাউন্ট ক্যালকুলেশন করব।
 * 
 * শেখার বিষয়সমূহ:
 * ১. বইয়ের পাতার সংখ্যার ওপর ভিত্তি করে বুক টাইপ (যেমন- Thick Book বা পাতলা বই) রিটার্ন করা।
 * ২. মেম্বার ফাংশনের মাধ্যমে প্রাইস কমানো (Discount)।
 */