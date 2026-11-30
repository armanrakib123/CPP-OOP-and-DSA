#include <iostream>
#include <queue>
#include <vector>

using namespace std;

// ১. Base Interface
class ISeatManager {
public:
    virtual int reserve() = 0;
    virtual void unreserve(int seatNumber) = 0;
    virtual ~ISeatManager() {}
};

// ২. Concrete Min-Heap Implementation
class MinHeapSeatManager : public ISeatManager {
private:
    // Min-Heap (সবচেয়ে ছোট ইলিমেন্ট সবসময় রুট/টপে থাকবে)
    priority_queue<int, vector<int>, greater<int>> availableSeats;

public:
    // কনস্ট্রাক্টর: শুরুতে ১ থেকে N পর্যন্ত সব সিট মিন-হিপে পুশ করা হবে
    MinHeapSeatManager(int n) {
        for (int i = 1; i <= n; i++) {
            availableSeats.push(i);
        }
        cout << "[System] Initialized Seat Manager with " << n << " seats." << endl;
    }

    // O(log N) Time Complexity
    int reserve() override {
        // সবচেয়ে ছোট সিটটি হিপের টপে আছে
        int topSeat = availableSeats.top();
        availableSeats.pop(); // সিটটি রিজার্ভ হয়ে গেল, তাই হিপ থেকে রিমুভ করলাম
        
        cout << "[Reserve] Reserved seat number: " << topSeat << endl;
        return topSeat;
    }

    // O(log N) Time Complexity
    void unreserve(int seatNumber) override {
        // সিটটি আন-রিজার্ভ হলো, তাই পুনরায় মিন-হিপে পুশ করে দিলাম
        availableSeats.push(seatNumber);
        cout << "[Unreserve] Made seat number " << seatNumber << " available again." << endl;
    }
};

int main() {
    cout << "--- Seat Reservation Manager ---" << endl;

    // পলিমরফিক পয়েন্টার ব্যবহার করে ৫টি সিট নিয়ে সিস্টেম ইনিশিয়ালাইজ করা
    ISeatManager* manager = new MinHeapSeatManager(5);

    // প্রথম রিজার্ভ (সবচেয়ে ছোট সিট ১ হওয়া উচিত)
    manager->reserve(); 
    
    // দ্বিতীয় রিজার্ভ (২ হওয়া উচিত)
    manager->reserve(); 

    // ২ নম্বর সিট ক্যানসেল বা আন-রিজার্ভ করা হলো
    manager->unreserve(2);

    // আবার রিজার্ভ করলে এখন ২ ফাঁকা আছে, তাই ২ ই রিটার্ন হওয়া উচিত
    manager->reserve();
    
    // এরপর ৩, ৪ রিজার্ভ হবে
    manager->reserve();
    manager->reserve();

    // ৫ নম্বর সিট আন-রিজার্ভ করা হলো
    manager->unreserve(5);

    delete manager;
    return 0;
}

























/**
 * Topic: System Design - LeetCode 1845 (Seat Reservation Manager) using Polymorphism
 * File: 28_Design_Seat_Manager.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 1845 প্রবলেম। একটি সিট রিজার্ভেশন সিস্টেমে ১ থেকে N পর্যন্ত সিট আছে। 
 * রিকোয়েস্ট আসলে সবসময় সবচেয়ে ছোট নাম্বারের ফাঁকা সিটটি রিজার্ভ করে দিতে হবে। 
 * আবার চাইলে যেকোনো সিট আন-রিজার্ভ (unreserve) করা যাবে।
 * 
 * ইনহেরিটেন্স ও পলিমরফিজম ডিজাইন:
 * ১. Base Class `ISeatManager`: সিট রিজার্ভ এবং আন-রিজার্ভ করার পলিমরফিক ইন্টারফেস।
 * ২. Derived Class `MinHeapSeatManager`: C++ এর `priority_queue` (Min-Heap) ব্যবহার করে 
 *    অত্যন্ত দ্রুত O(log N) সময়ে সবচেয়ে ছোট সিট নম্বরটি বের করে আনবে।
 */