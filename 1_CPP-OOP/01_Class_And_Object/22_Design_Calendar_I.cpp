#include <iostream>
#include <set>
#include <algorithm>

using namespace std;

class MyCalendar {
private:
    // pair<start, end> স্টোর করার জন্য set ব্যবহার করছি
    set<pair<int, int>> bookings;

public:
    MyCalendar() {
        // কনস্ট্রাক্টর ইনিশিয়ালাইজেশন
    }

    // বুকিং মেথড: যদি ওভারল্যাপ না থাকে তবে true রিটার্ন করে বুক করে নেবে, অন্যথায় false.
    bool book(int start, int end) {
        // lower_bound() দিয়ে এমন প্রথম ইভেন্টটি খুঁজব যার start সময়টি আমাদের বর্তমান start এর সমান বা বড়।
        auto nextBook = bookings.lower_bound({start, end});

        // কন্ডিশন ১: পরবর্তী বুকিংয়ের শুরু যদি আমাদের বুকিং শেষ হওয়ার আগে হয়, তবে ওভারল্যাপ হবে।
        if (nextBook != bookings.end() && nextBook->first < end) {
            return false;
        }

        // কন্ডিশন ২: পূর্ববর্তী বুকিংয়ের শেষ সময় যদি আমাদের বুকিং শুরুর পরে হয়, তবে ওভারল্যাপ হবে।
        if (nextBook != bookings.begin()) {
            auto prevBook = prev(nextBook);
            if (prevBook->second > start) {
                return false;
            }
        }

        // কোনো ওভারল্যাপ না থাকলে বুকিং সফলভাবে যুক্ত হবে
        bookings.insert({start, end});
        return true;
    }
};

int main() {
    MyCalendar myCalendar;

    // বুকিং টেস্ট কেস ১: [10, 20)
    cout << "Book [10, 20): " << (myCalendar.book(10, 20) ? "Success (True)" : "Failed (False)") << endl;

    // বুকিং টেস্ট কেস ২: [15, 25) -> ওভারল্যাপ করবে (১০-২০ এর সাথে ১৫ ওভারল্যাপড)
    cout << "Book [15, 25): " << (myCalendar.book(15, 25) ? "Success (True)" : "Failed (False)") << endl;

    // বুকিং টেস্ট কেস ৩: [20, 30) -> ওভারল্যাপ করবে না (২০ থেকে শুরু, আগেরটি ২০ এ শেষ)
    cout << "Book [20, 30): " << (myCalendar.book(20, 30) ? "Success (True)" : "Failed (False)") << endl;

    // বুকিং টেস্ট কেস ৪: [5, 10) -> ওভারল্যাপ করবে না
    cout << "Book [5, 10) : " << (myCalendar.book(5, 10) ? "Success (True)" : "Failed (False)") << endl;

    // বুকিং টেস্ট কেস ৫: [8, 12) -> ওভারল্যাপ করবে (৫-১০ এবং ১০-২০ এর সাথে ৮-১২ ওভারল্যাপড)
    cout << "Book [8, 12) : " << (myCalendar.book(8, 12) ? "Success (True)" : "Failed (False)") << endl;

    return 0;
}































/**
 * Topic: Class Design - LeetCode 729 (My Calendar I)
 * File: 22_Design_Calendar_I.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি একটি জনপ্রিয় FAANG ইন্টারভিউ প্রবলেম (LeetCode 729)। 
 * প্রবলেমটি হলো এমন একটি ক্যালেন্ডার বুকিং সিস্টেম বানানো যেখানে নতুন কোনো ইভেন্ট বুক করার সময় 
 * তা পূর্বের কোনো বুকিংয়ের সাথে ওভারল্যাপ (Overlap / সংঘর্ষ) করছে কিনা তা চেক করতে হবে।
 * 
 * ইভেন্টগুলো [start, end) ফরম্যাটে থাকে (হাফ-ওপেন ইন্টারভাল, যেমন- [10, 20) মানে ১০ থেকে ১৯ মিনিট পর্যন্ত বুকড)।
 * 
 * অপ্টিমাইজড অ্যাপ্রোচ (O(log N) time):
 * - আমরা যদি সাধারণ ভেক্টর দিয়ে লিনিয়ার সার্চ করি, তবে প্রতি বুকিংয়ে O(N) সময় লাগবে।
 * - ইন্টারভিউতে ভালো ইমপ্যাক্ট তৈরি করতে আমরা `std::set` ব্যবহার করব। `std::set` ব্যাকগ্রাউন্ডে 
 *   Balanced BST (Red-Black Tree) ব্যবহার করে স্বয়ংক্রিয়ভাবে ইভেন্টগুলোকে শর্টেড আকারে রাখে।
 * - `lower_bound()` ব্যবহার করে আমরা লগারিদমিক টাইমে O(log N) ওভারল্যাপ চেক করতে পারব।
 */