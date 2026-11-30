#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

class TextEditor {
private:
    string left;  // কার্সারের বাম দিকের টেক্সট
    string right; // কার্সারের ডান দিকের টেক্সট (রিভার্স অর্ডারে স্টোর করা)

    // কার্সারের বামের সর্বোচ্চ ১০টি ক্যারেক্টার রিটার্ন করার হেল্পার ফাংশন
    string getLeftHelper() {
        int len = min(10, (int)left.length());
        return left.substr(left.length() - len);
    }

public:
    TextEditor() {
        // কনস্ট্রাক্টরে খালি টেক্সট
    }

    // কার্সারের অবস্থানে টেক্সট অ্যাড করা
    void addText(string text) {
        left += text; // বামে যোগ হবে
    }

    // কার্সারের বামে থাকা k টি ক্যারেক্টার মুছে ফেলা
    int deleteText(int k) {
        int charsToDelete = min(k, (int)left.length());
        left.resize(left.length() - charsToDelete); // সাইজ ছোট করে মুছে ফেলা হলো
        return charsToDelete;
    }

    // কার্সার বামে সরানো
    string cursorLeft(int k) {
        int moveCount = min(k, (int)left.length());
        for (int i = 0; i < moveCount; i++) {
            right.push_back(left.back()); // বাম থেকে ডানে ট্রান্সফার
            left.pop_back();
        }
        return getLeftHelper();
    }

    // কার্সার ডানে সরানো
    string cursorRight(int k) {
        int moveCount = min(k, (int)right.length());
        for (int i = 0; i < moveCount; i++) {
            left.push_back(right.back()); // ডান থেকে বামে ট্রান্সফার
            right.pop_back();
        }
        return getLeftHelper();
    }
};

int main() {
    TextEditor editor;

    cout << "Adding text 'hello'..." << endl;
    editor.addText("hello");

    cout << "Delete 2 characters: " << editor.deleteText(2) << " (Expected: 2)" << endl; 
    // অবশিষ্ট টেক্সট: "hel|"

    cout << "\nAdding text 'pworld'..." << endl;
    editor.addText("pworld"); // টেক্সট: "helpworld|"

    cout << "Move cursor left by 5: " << editor.cursorLeft(5) << " (Expected: hel)" << endl;
    // কার্সারের অবস্থান: "hel|pworld" (বাম দিকে ৩টি ক্যারেক্টার 'hel')

    cout << "Move cursor right by 2: " << editor.cursorRight(2) << " (Expected: helpw)" << endl;
    // কার্সারের অবস্থান: "helpw|orld" (বামে ৫টি ক্যারেক্টার 'helpw')

    cout << "Delete 3 characters: " << editor.deleteText(3) << " (Expected: 3)" << endl;
    // কার্সারের অবস্থান: "he|orld" (বামে ২টি ক্যারেক্টার 'he')

    cout << "Move cursor left by 2: " << editor.cursorLeft(2) << " (Expected: empty string)" << endl;
    // কার্সারের অবস্থান: "|heorld" (বামে কিছু নেই)

    return 0;
}


























/**
 * Topic: Class Design - LeetCode 2296 (Design a Text Editor)
 * File: 26_Design_Text_Editor.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 2296 (Design a Text Editor) প্রবলেম।
 * আমরা একটি শক্তিশালী টেক্সট এডিটর এবং কার্সার মুভমেন্ট ব্যাকএন্ড সিস্টেম ডিজাইন করব।
 * 
 * অপ্টিমাইজড ডিজাইন (Two-Stack Model):
 * - যদি আমরা পুরো টেক্সটকে একটি সিঙ্গেল স্ট্রিংয়ে রাখি, তবে কার্সারের অবস্থানে টেক্সট ইনসার্ট বা ডিলিট করতে ও পুরো স্ট্রিং শিফট করতে O(N) টাইম লাগবে।
 * - সমাধান হিসেবে আমরা "Two Stack" বা দুটি স্ট্রিং ব্যবহার করব:
 *   ১. `left`: কার্সারের বাম পাশের সমস্ত টেক্সট (স্বাভাবিক ক্রমে)।
 *   ২. `right`: কার্সারের ডান পাশের সমস্ত টেক্সট (উল্টো বা রিভার্স ক্রমে, যাতে পুশ/পপ অপারেশন ও(১) এ করা যায়)।
 * - কার্সার বামে নেওয়া (`cursorLeft`): `left` এর শেষ থেকে ক্যারেক্টার নিয়ে `right` এর শেষে পুশ করা।
 * - কার্সার ডানে নেওয়া (`cursorRight`): `right` এর শেষ থেকে ক্যারেক্টার নিয়ে `left` এর শেষে পুশ করা।
 * - টেক্সট ডিলিট (`deleteText`): `left` এর শেষ থেকে নির্দিষ্ট ক্যারেক্টার ছেঁটে ফেলা (`pop_back`)।
 */