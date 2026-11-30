#include <iostream>
#include <string>

using namespace std;

class Flight {
private:
    string flightNumber;
    int totalSeats;
    int bookedSeats;

public:
    Flight(string fNum, int capacity) {
        flightNumber = fNum;
        totalSeats = (capacity > 0) ? capacity : 100; // ডিফল্ট ক্যাপাসিটি ১০০
        bookedSeats = 0;
    }

    // --- GETTERS ---
    string getFlightNumber() const { return flightNumber; }
    int getAvailableSeats() const { return totalSeats - bookedSeats; }

    // --- SECURE BUSINESS LOGIC ---
    
    // সিট বুকিং মেথড
    void bookSeat(int numSeats) {
        if (numSeats <= 0) {
            cout << "[Error] Invalid number of seats requested." << endl;
            return;
        }

        if (numSeats > getAvailableSeats()) {
            cout << "[Booking Failed] Not enough seats available! Only " 
                 << getAvailableSeats() << " seats left." << endl;
        } else {
            bookedSeats += numSeats;
            cout << "[Booking Success] " << numSeats << " seat(s) booked for flight " << flightNumber << "." << endl;
        }
    }

    // সিট ক্যানসেল করার মেথড
    void cancelSeat(int numSeats) {
        if (numSeats <= 0) {
            cout << "[Error] Invalid cancellation amount." << endl;
            return;
        }

        if (numSeats > bookedSeats) {
            cout << "[Error] Cannot cancel more seats than currently booked (" << bookedSeats << ")." << endl;
        } else {
            bookedSeats -= numSeats;
            cout << "[Cancellation Success] " << numSeats << " seat(s) cancelled." << endl;
            cout << "Updated Available Seats: " << getAvailableSeats() << endl;
        }
    }
};

int main() {
    cout << "--- Initializing Flight BD-777 (Capacity: 5) ---" << endl;
    Flight bd777("BD-777", 5);

    cout << "Available Seats: " << bd777.getAvailableSeats() << endl;

    // ১. স্বাভাবিক বুকিং
    cout << "\nBooking 3 seats..." << endl;
    bd777.bookSeat(3);

    // ২. ওভারবুকিং (Overbooking) করার চেষ্টা
    cout << "\nAttempting to book 3 more seats..." << endl;
    bd777.bookSeat(3); // ফেইল করবে কারণ আর মাত্র ২টি সিট বাকি

    // ৩. বাকি সিটগুলো বুকিং
    cout << "\nBooking 2 seats..." << endl;
    bd777.bookSeat(2); // এখন সিট ফুল

    // ৪. ইনভ্যালিড ক্যানসেলেশন
    cout << "\nAttempting to cancel 10 seats..." << endl;
    bd777.cancelSeat(10); // ফেইল করবে কারণ বুক হয়েছে ৫টি

    // ৫. বৈধ ক্যানসেলেশন
    cout << "\nCanceling 1 seat..." << endl;
    bd777.cancelSeat(1);

    return 0;
}































/**
 * Topic: Airline Reservation Encapsulation
 * File: 20_Airline_Reservation.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা একটি এয়ারলাইন রিজার্ভেশন সিস্টেম ডিজাইন করব।
 * 
 * রুলস:
 * ১. ফ্লাইটের `totalSeats` এবং `bookedSeats` সম্পূর্ণ প্রাইভেট থাকবে। 
 * ২. যদি এটি পাবলিক থাকত, তবে হ্যাকাররা সরাসরি `bookedSeats` কমিয়ে দিয়ে সিট চুরি করতে পারত 
 *    বা সিট ক্যাপাসিটির চেয়ে বেশি বুকিং (Overbooking) করে ফেলতে পারত।
 * ৩. এনক্যাপসুলেশনের মাধ্যমে আমরা `bookSeat()` এবং `cancelSeat()` মেথড রাখব, যা সিট ক্যাপাসিটি চেক করে 
 *    তারপরেই বুকিং বা ক্যানসেল করবে।
 */
