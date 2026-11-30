#include <iostream>
#include <string>
#include <vector>

using namespace std;

// লেভেল ১: Base Component Class
class FSNode {
protected:
    string name;
    int size; // বাইটে সাইজ

public:
    FSNode(string n, int s) : name(n), size(s) {}

    virtual void printDetails(int indent = 0) const = 0; // পিওর ভার্চুয়াল মেথড

    string getName() const { return name; }
    virtual int getSize() const { return size; }
    virtual ~FSNode() {}
};

// লেভেল ২: File Class (Leaf Node)
class File : public FSNode {
private:
    string extension;

public:
    File(string n, int s, string ext) : FSNode(n, s), extension(ext) {}

    void printDetails(int indent = 0) const override {
        // ইনডেন্টেশন প্রিন্ট করা রিডেবিলিটির জন্য
        for (int i = 0; i < indent; i++) cout << "  ";
        cout << "📄 [File] " << name << "." << extension << " (" << size << " bytes)" << endl;
    }
};

// লেভেল ২: Directory Class (Composite Node)
class Directory : public FSNode {
private:
    vector<FSNode*> children; // পলিমরফিক ভেক্টর (ফাইল বা ডিরেক্টরি দুই-ই থাকতে পারে)

public:
    Directory(string n) : FSNode(n, 0) {}

    // নোড যোগ করার মেথড
    void addNode(FSNode* node) {
        children.push_back(node);
    }

    // ডিরেক্টরির রিকার্সিভ সাইজ ক্যালকুলেশন
    int getSize() const override {
        int totalSize = 0;
        for (FSNode* child : children) {
            totalSize += child->getSize(); // রিকার্সিভলি প্রতিটি চাইল্ডের সাইজ যোগ করা হচ্ছে
        }
        return totalSize;
    }

    void printDetails(int indent = 0) const override {
        for (int i = 0; i < indent; i++) cout << "  ";
        cout << "📁 [Dir] " << name << " (" << getSize() << " bytes total)" << endl;
        
        // রিকার্সিভলি ভেতরের সমস্ত চাইল্ড নোডের ডিটেইলস প্রিন্ট করা হচ্ছে
        for (FSNode* child : children) {
            child->printDetails(indent + 1);
        }
    }

    // ডেসট্রাক্টরে ডাইনামিক মেমরি রিলিজ করা
    ~Directory() {
        for (FSNode* child : children) {
            delete child;
        }
    }
};

int main() {
    cout << "--- File System Hierarchy Simulation ---" << endl;

    // একটি রুট ডিরেক্টরি তৈরি
    Directory* root = new Directory("root");

    // কিছু ফাইল তৈরি করা হচ্ছে
    File* file1 = new File("config", 1024, "json");
    File* file2 = new File("index", 2048, "html");

    root->addNode(file1);
    root->addNode(file2);

    // একটি সাব-ডিরেক্টরি তৈরি করা হচ্ছে
    Directory* srcDir = new Directory("src");
    File* codeFile = new File("main", 5120, "cpp");
    srcDir->addNode(codeFile);

    // রুট ডিরেক্টরিতে সাব-ডিরেক্টরি যোগ
    root->addNode(srcDir);

    // সম্পূর্ণ ফাইল সিস্টেম স্ট্রাকচার রিকার্সিভলি দেখা
    root->printDetails();

    // মেমরি ডিলিট করা (রুট ডিলিট করলে এর ডেসট্রাক্টর রিকার্সিভলি বাকিদেরও ডিলিট করবে)
    delete root;

    return 0;
}


























/**
 * Topic: File System Hierarchy (Composite Design Pattern)
 * File: 18_File_System_Hierarchy.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * অপারেটিং সিস্টেমে ফাইল ও ডিরেক্টরি ম্যানেজ করতে 'Composite Design Pattern' ব্যবহার করা হয়, 
 * যা ইনহেরিটেন্সের একটি চমৎকার বাস্তব উদাহরণ।
 * 
 * জেনারেশন লেভেল:
 *               [ FSNode ] (Base / Component)
 *              /          \
 *         [ File ]      [ Directory ] (Leaf and Composite)
 * 
 * রুলস:
 * ১. `FSNode` হলো একটি সাধারণ ইন্টারফেস বা বেইজ ক্লাস।
 * ২. `File` হলো একটি সাধারণ ফাইল যা আর কোনো চাইল্ড নোড ধারণ করতে পারে না (Leaf)।
 * ৩. `Directory` হলো ফোল্ডার যা ফাইল বা অন্যান্য ফোল্ডারকে নিজের ভেতর রাখতে পারে (Composite)।
 * ৪. ডিরেক্টরি তার চাইল্ড নোডগুলোর ডিটেইলস রিকার্সিভলি (Recursively) প্রিন্ট করতে পারে।
 */