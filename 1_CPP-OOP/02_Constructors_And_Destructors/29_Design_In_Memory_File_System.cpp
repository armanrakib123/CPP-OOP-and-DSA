#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <sstream>

using namespace std;

class FileSystem {
private:
    struct FSNode {
        bool isFile;
        string content;
        map<string, FSNode*> children; // map keeps keys sorted lexicographically

        FSNode() : isFile(false), content("") {}
    };

    FSNode* root;

    // পাথ ভাঙার হেল্পার ফাংশন (যেমন: "/a/b/c" -> ["a", "b", "c"])
    vector<string> parsePath(const string &path) {
        vector<string> parts;
        stringstream ss(path);
        string part;
        while (getline(ss, part, '/')) {
            if (!part.empty()) {
                parts.push_back(part);
            }
        }
        return parts;
    }

    // রিকার্সিভ মেমরি ডিলিট করার হেল্পার (Destructor Helper)
    void deleteTree(FSNode* node) {
        if (!node) return;
        for (auto &pair : node->children) {
            deleteTree(pair.second);
        }
        delete node;
    }

public:
    FileSystem() {
        root = new FSNode();
    }

    // ডেস্ট্রাক্টরে পুরো ফাইল সিস্টেমের হিপ মেমরি মুক্ত করা
    ~FileSystem() {
        deleteTree(root);
        cout << "[FileSystem Destructor] All directories and files memory cleared recursively." << endl;
    }

    // ডিরেক্টরি তৈরি করা
    void mkdir(string path) {
        auto parts = parsePath(path);
        FSNode* curr = root;
        for (const string &part : parts) {
            if (curr->children.find(part) == curr->children.end()) {
                curr->children[part] = new FSNode();
            }
            curr = curr->children[part];
        }
    }

    // ফাইল কন্টেন্ট অ্যাড করা
    void addContentToFile(string filePath, string content) {
        auto parts = parsePath(filePath);
        FSNode* curr = root;
        
        // শেষ উপাদানটির আগ পর্যন্ত ডিরেক্টরি ট্রাভার্স/তৈরি করা
        for (size_t i = 0; i < parts.size() - 1; i++) {
            string part = parts[i];
            if (curr->children.find(part) == curr->children.end()) {
                curr->children[part] = new FSNode();
            }
            curr = curr->children[part];
        }

        // শেষ উপাদানটি হলো ফাইল নাম
        string fileName = parts.back();
        if (curr->children.find(fileName) == curr->children.end()) {
            curr->children[fileName] = new FSNode();
            curr->children[fileName]->isFile = true;
        }
        
        curr->children[fileName]->content += content; // অ্যাপেন্ড করা হচ্ছে
    }

    // ফাইল কন্টেন্ট রিড করা
    string readContentFromFile(string filePath) {
        auto parts = parsePath(filePath);
        FSNode* curr = root;
        for (const string &part : parts) {
            curr = curr->children[part];
        }
        return curr->content;
    }

    // ফাইল ও ডিরেক্টরি তালিকা প্রদর্শন
    vector<string> ls(string path) {
        auto parts = parsePath(path);
        FSNode* curr = root;
        
        // পাথ অনুযায়ী নিচে নামা
        for (const string &part : parts) {
            curr = curr->children[part];
        }

        // যদি এটি ফাইল হয়, তবে শুধু ফাইলের নাম রিটার্ন করব
        if (curr->isFile) {
            return {parts.back()};
        }

        // ডিরেক্টরি হলে এর সব চাইল্ড আইটেমের নাম রিটার্ন করব (ম্যাপের কি-গুলো অলরেডি সর্টেড)
        vector<string> result;
        for (const auto &pair : curr->children) {
            result.push_back(pair.first);
        }
        return result;
    }
};

int main() {
    FileSystem fs;

    // ১. রুট ডিরেক্টরি খালি কিনা চেক
    cout << "ls / initially: ";
    auto list1 = fs.ls("/");
    for (string s : list1) cout << s << " "; // Expected: empty
    cout << endl;

    // ২. ডিরেক্টরি তৈরি
    cout << "Creating directory /a/b/c..." << endl;
    fs.mkdir("/a/b/c");

    // ৩. ফাইলে কন্টেন্ট অ্যাড
    cout << "Writing to /a/b/c/d.txt..." << endl;
    fs.addContentToFile("/a/b/c/d.txt", "Hello World");

    // ৪. রুট ls
    cout << "ls /: ";
    auto list2 = fs.ls("/");
    for (string s : list2) cout << s << " "; // Expected: a
    cout << endl;

    // ৫. ফাইল সম্বলিত ডিরেক্টরি ls
    cout << "ls /a/b/c: ";
    auto list3 = fs.ls("/a/b/c");
    for (string s : list3) cout << s << " "; // Expected: d.txt
    cout << endl;

    // ৬. ফাইল রিড
    cout << "Read /a/b/c/d.txt: " << fs.readContentFromFile("/a/b/c/d.txt") << " (Expected: Hello World)" << endl;

    return 0;
}





























/**
 * Topic: Class Design - LeetCode 588 (Design In-Memory File System)
 * File: 29_Design_In_Memory_File_System.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 588 (Design In-Memory File System) প্রবলেম। এটি একটি অত্যন্ত পপুলার এবং অ্যাডভান্সড FAANG (Google/Uber/Microsoft) প্রবলেম।
 * 
 * রুলস ও আর্কিটেকচার:
 * ১. `ls(path)`: 
 *    - পাথটি ফাইল হলে শুধু ফাইলের নাম রিটার্ন করবে।
 *    - পাথটি ডিরেক্টরি হলে ওই ডিরেক্টরির ভেতরের ফাইল ও ডিরেক্টরিগুলোর নাম অ্যালফাবেটিকালি বা সর্টেড ক্রমে রিটার্ন করবে।
 * ২. `mkdir(path)`: পাথ অনুযায়ী সম্পূর্ণ ডিরেক্টরি স্ট্রাকচার তৈরি করবে।
 * ৩. `addContentToFile(filePath, content)`: ফাইল না থাকলে তৈরি করবে এবং থাকলে তার কন্টেন্ট অ্যাপেন্ড (জোড়া দেওয়া) করবে।
 * ৪. `readContentFromFile(filePath)`: ফাইল কন্টেন্ট রিটার্ন করবে।
 * 
 * অপ্টিমাইজড মেমরি ও ডেটা স্ট্রাকচার (Trie/Tree approach):
 * - আমরা একটি ডিরেক্টরি ট্রি বানাব যেখানে প্রতিটি নোড `FSNode` হবে। 
 * - `FSNode` এ থাকবে:
 *   - `isFile`: ফাইল নাকি ডিরেক্টরি নির্দেশক ফ্ল্যাগ।
 *   - `content`: ফাইল কন্টেন্ট স্ট্রিং।
 *   - `children`: `std::map<string, FSNode*>` (std::map ব্যবহার করায় এর কি-গুলো নিজে থেকেই অ্যালফাবেটিকালি সর্টেড থাকে, যা ls() মেথডে ও(১) এ সর্টিং রেজাল্ট দেয়)।
 * - ডেস্ট্রাক্টরে রিকার্সিভলি (Recursive cleanup) ট্রি-র সব মেমরি ডিলিট করা হয়েছে।
 */