#include <iostream>
#include <unordered_map>
#include <string>

using namespace std;

class FileSystem {
private:
    unordered_map<string, int> pathMap;

public:
    FileSystem() {
        // রুট পাথ বা ফাঁকা পাথ ডিফল্টভাবে এক্সিস্ট করে
        pathMap[""] = 0; 
    }

    bool createPath(string path, int value) {
        // ১. বেসিক ভ্যালিডেশন: পাথ খালি হতে পারবে না বা শুধু "/" হতে পারবে না বা প্রথম ক্যারেক্টার "/" হতে হবে
        if (path.empty() || path == "/" || path[0] != '/') {
            return false;
        }

        // ২. পাথটি অলরেডি আছে কিনা চেক
        if (pathMap.find(path) != pathMap.end()) {
            return false;
        }

        // ৩. প্যারেন্ট পাথ খোঁজা (যেমন: "/a/b/c" এর প্যারেন্ট "/a/b")
        int lastSlash = path.find_last_of('/');
        string parent = path.substr(0, lastSlash);

        // ৪. প্যারেন্ট পাথ যদি ম্যাপে না থাকে, তবে চাইল্ড পাথ তৈরি করা যাবে না
        if (pathMap.find(parent) == pathMap.end()) {
            return false;
        }

        // ৫. পাথটি তৈরি করে ভ্যালু স্টোর করা
        pathMap[path] = value;
        return true;
    }

    int get(string path) {
        if (pathMap.find(path) == pathMap.end()) {
            return -1; // পাথ নেই
        }
        return pathMap[path];
    }
};

int main() {
    FileSystem fs;

    // ১. "/a" তৈরি (প্যারেন্ট রুট, সফল হবে)
    cout << "Create /a: " << (fs.createPath("/a", 1) ? "Success" : "Failed") << endl;
    cout << "Get /a   : " << fs.get("/a") << " (Expected: 1)" << endl;

    // ২. "/a/b" তৈরি (প্যারেন্ট "/a" আছে, সফল হবে)
    cout << "Create /a/b: " << (fs.createPath("/a/b", 2) ? "Success" : "Failed") << endl;
    cout << "Get /a/b   : " << fs.get("/a/b") << " (Expected: 2)" << endl;

    // ৩. "/c/d" তৈরি (প্যারেন্ট "/c" নেই, ব্যর্থ হবে)
    cout << "Create /c/d (should fail): " << (fs.createPath("/c/d", 3) ? "Success" : "Failed") << endl;

    // ৪. ডুপ্লিকেট "/a" তৈরি (ব্যর্থ হবে)
    cout << "Create /a again (should fail): " << (fs.createPath("/a", 4) ? "Success" : "Failed") << endl;

    return 0;
}

































/**
 * Topic: Class Design - LeetCode 1166 (Design File System)
 * File: 27_Design_File_System.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 1166 (Design File System) প্রবলেম।
 * এখানে আমরা একটি পাথ-ভ্যালু ফাইল সিস্টেম ক্লাস ডিজাইন করব যা ডিরেক্টরি পাথ তৈরি এবং রিড করা সাপোর্ট করে।
 * 
 * রুলস ও লজিক:
 * ১. `createPath(path, value)`: নতুন ফাইল পাথ তৈরি করে তার সাথে একটি ভ্যালু অ্যাসোসিয়েট করে।
 *    - পাথটি যদি আগে থেকেই থাকে, তবে তৈরি করতে দেবে না (রিটার্ন false)।
 *    - পাথের প্যারেন্ট পাথটি (Parent path) অবশ্যই সিস্টেমে আগে থেকে থাকতে হবে (যেমন- `/a/b` তৈরি করতে হলে `/a` থাকা আবশ্যক, তবে `/a` এর জন্য প্যারেন্ট রুট `/` যা সর্বদা ভ্যালিড)।
 * ২. `get(path)`: পাথের ভ্যালু রিটার্ন করে। পাথ না থাকলে -১।
 * 
 * ইমপ্লিমেন্টেশন মেথড:
 * - আমরা একটি `unordered_map<string, int>` ব্যবহার করে পাথ এবং তার অ্যাসোসিয়েটেড ভ্যালু স্টোর করব।
 * - স্ট্রিং ম্যানিপুলেশনের মাধ্যমে পাথের শেষ `/` ইনডেক্স খুঁজে তার প্যারেন্ট পাথ আলাদা করা এবং প্যারেন্টটি ম্যাপে আছে কিনা চেক করা।
 */