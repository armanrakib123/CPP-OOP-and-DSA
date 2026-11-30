#include <iostream>
#include <string>
#include <algorithm> // for std::swap

using namespace std;

class Bitset {
private:
    string bits;
    string flippedBits;
    int countOnes;
    int totalSize;

public:
    // কনস্ট্রাক্টর: সাইজ অনুযায়ী 0 এবং 1 দিয়ে স্ট্রিং ইনিশিয়ালাইজ করা
    Bitset(int size) {
        totalSize = size;
        bits = string(size, '0');         // অরিজিনাল সব 0
        flippedBits = string(size, '1');  // ফ্লিপড অবস্থায় সব 1
        countOnes = 0;
    }

    // নির্দিষ্ট ইনডেক্সের বিটকে 1 করা
    void fix(int idx) {
        if (bits[idx] == '0') {
            bits[idx] = '1';
            flippedBits[idx] = '0';
            countOnes++; // 1 এর সংখ্যা বাড়ল
        }
    }

    // নির্দিষ্ট ইনডেক্সের বিটকে 0 করা
    void unfix(int idx) {
        if (bits[idx] == '1') {
            bits[idx] = '0';
            flippedBits[idx] = '1';
            countOnes--; // 1 এর সংখ্যা কমল
        }
    }

    // সব বিট উল্টে দেওয়া (O(1) Time)
    void flip() {
        swap(bits, flippedBits); // রেফারেন্স অদলবদল!
        countOnes = totalSize - countOnes; // 1 এর সংখ্যা উল্টে গেল
    }

    // সব বিট 1 কিনা চেক
    bool all() {
        return countOnes == totalSize;
    }

    // কমপক্ষে একটি বিট 1 আছে কিনা চেক
    bool one() {
        return countOnes > 0;
    }

    // কতগুলো বিট 1 আছে তা কাউন্ট করা
    int count() {
        return countOnes;
    }

    // বিটসেটটিকে স্ট্রিং হিসেবে দেখা
    string toString() {
        return bits;
    }
};

int main() {
    cout << "--- Initializing Bitset of size 5 ---" << endl;
    Bitset bs(5);

    // ১. শুরুতে প্রিন্ট
    cout << "Initial: " << bs.toString() << endl;

    // ২. ১ ও ৩ নম্বর ইনডেক্স ফিক্স করা
    bs.fix(1);
    bs.fix(3);
    cout << "After fix(1), fix(3): " << bs.toString() << " | Count of 1s: " << bs.count() << endl;

    // ৩. O(1) ফ্লিপ অপারেশন
    cout << "\nFlipping the bits in O(1) time..." << endl;
    bs.flip();
    cout << "After flip(): " << bs.toString() << " | Count of 1s: " << bs.count() << endl;

    // ৪. সব বিট ১ কিনা চেক
    cout << "Are all bits 1? " << (bs.all() ? "Yes" : "No") << endl;

    // ৫. ২ নম্বর ইনডেক্স আনফিক্স করা
    bs.unfix(2);
    cout << "\nAfter unfix(2): " << bs.toString() << " | Count of 1s: " << bs.count() << endl;

    // ৬. আবার ফ্লিপ করা
    cout << "Flipping again..." << endl;
    bs.flip();
    cout << "Final state: " << bs.toString() << endl;

    return 0;
}



























/**
 * Topic: System Design - LeetCode 2166 (Design Bitset)
 * File: 23_Design_Bitset.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 2166 (Design Bitset) প্রবলেম।
 * এখানে আমরা এনক্যাপসুলেশন ব্যবহার করে একটি কাস্টম Bitset তৈরি করব।
 * 
 * সবচেয়ে বড় চ্যালেঞ্জ: `flip()` অপারেশনকে (সব ০ কে ১ এবং ১ কে ০ করা) O(1) বা কনস্ট্যান্ট টাইমে করতে হবে।
 * যদি আমরা লুপ চালিয়ে প্রতিটি বিট পাল্টাতে যাই, তবে O(N) টাইম লাগবে যা অনেক ধীরগতির।
 * 
 * এনক্যাপসুলেটেড অপ্টিমাইজেশন (Dual State Model):
 * - আমরা ক্লাসের ভেতর দুটি স্ট্রিং মেইনটেইন করব:
 *   ১. `bits`: বর্তমান বিটগুলোর অরিজিনাল অবস্থা।
 *   ২. `flippedBits`: বর্তমান বিটগুলোর ঠিক উল্টো অবস্থা।
 * - যখন `fix()` বা `unfix()` কল করা হবে, তখন আমরা দুটি স্ট্রিংকেই আপডেট করব (যা O(1) টাইম নেয়)।
 * - যখন `flip()` কল করা হবে, আমরা শুধু `bits` এবং `flippedBits` এর রেফারেন্স সোয়াপ (swap) করে দেব!
 *   (C++ এ স্ট্রিং সোয়াপ O(1) টাইম নেয়)। 
 * - বাইরের কেউ জানবেও না যে ভেতরে কীভাবে ম্যাজিকের মতো ফ্লিপিং হচ্ছে। এটাই ডেটা হাইডিং বা এনক্যাপসুলেশনের শক্তি।
 */
