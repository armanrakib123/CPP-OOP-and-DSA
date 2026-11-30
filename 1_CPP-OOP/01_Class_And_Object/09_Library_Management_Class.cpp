#include <iostream>
#include <string>

using namespace std;

class LibraryBook {
public:
    string bookTitle;
    string authorName;
    bool isIssued = false; 
    string borrowerName = "";

    void borrowBook(string borrower) {
        if (isIssued) {
            cout << "Sorry, '" << bookTitle << "' is already borrowed by " << borrowerName << "." << endl;
        } else {
            isIssued = true;
            borrowerName = borrower;
            cout << "Success: '" << bookTitle << "' has been issued to " << borrowerName << "." << endl;
        }
    }

    void returnBook() {
        if (!isIssued) {
            cout << "This book was not borrowed. No need to return!" << endl;
        } else {
            cout << "Success: '" << bookTitle << "' has been returned by " << borrowerName << "." << endl;
            isIssued = false;
            borrowerName = "";
        }
    }

    void displayStatus() {
        cout << "------------ BOOK STATUS ------------" << endl;
        cout << "Book Title  : " << bookTitle << endl;
        cout << "Author Name : " << authorName << endl;
        cout << "Availability: " << (isIssued ? "Borrowed (Unavailable)" : "Available in Library") << endl;
        if (isIssued) {
            cout << "Borrowed By : " << borrowerName << endl;
        }
        cout << "-------------------------------------" << endl;
    }
};

int main() {
    LibraryBook book;
    book.bookTitle = "The Clean Coder";
    book.authorName = "Robert C. Martin";

    book.displayStatus();

    cout << "\nRahim wants to borrow the book..." << endl;
    book.borrowBook("Rahim");
    book.displayStatus();

    cout << "\nKarim wants to borrow the same book..." << endl;
    book.borrowBook("Karim");

    cout << "\nRahim returns the book..." << endl;
    book.returnBook();
    book.displayStatus();

    cout << "\nTrying to return again..." << endl;
    book.returnBook();

    return 0;
}































/**
 * Topic: Library Management Class
 * File: 09_Library_Management_Class.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা লাইব্রেরি বুক ম্যানেজমেন্টের জন্য একটি ক্লাস তৈরি করা শিখব।
 * এখানে একটি বই ধার নেওয়া (Borrow) এবং ফেরত দেওয়া (Return) এর স্টেট ম্যানেজমেন্ট দেখানো হয়েছে।
 * 
 * শেখার বিষয়সমূহ:
 * ১. বুলিয়ান (Boolean) ফ্ল্যাগ ব্যবহার করে অবজেক্টের এভেলেবিলিটি (Availability) ট্র্যাক করা।
 * ২. একই বই একাধিক ব্যক্তি ধার নিতে গেলে সিস্টেমে কীভাবে হ্যান্ডেল করা যায় তার লজিক।
 */