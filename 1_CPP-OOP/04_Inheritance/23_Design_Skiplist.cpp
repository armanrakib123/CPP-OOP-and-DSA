#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

// ১. Base Class: Standard Linked List Node
class Node {
public:
    int val;
    Node* next;

    Node(int v) : val(v), next(nullptr) {}
    virtual ~Node() {}
};

// ২. Derived Class: Skip Node (Node কে ইনহেরিট করছে)
class SkipNode : public Node {
public:
    SkipNode* down; // নিচের লেভেলের একই নোডকে নির্দেশ করার পয়েন্টার

    SkipNode(int v) : Node(v), down(nullptr) {}
};

class Skiplist {
private:
    SkipNode* head;

public:
    Skiplist() {
        // শুরুতে একটি ডামি হেড নোড তৈরি করা হচ্ছে (সবচেয়ে ছোট মান দিয়ে)
        head = new SkipNode(-1);
        srand(time(nullptr));
    }

    // ১. সার্চিং অপারেশন
    bool search(int target) {
        SkipNode* curr = head;
        while (curr != nullptr) {
            // ডানে যেতে থাকা যতক্ষণ ডানের মান টার্গেটের চেয়ে ছোট
            while (curr->next != nullptr && curr->next->val < target) {
                curr = (SkipNode*)curr->next;
            }
            // যদি খুঁজে পাওয়া যায়
            if (curr->next != nullptr && curr->next->val == target) {
                return true;
            }
            // না পেলে নিচের লেভেলে নামা
            curr = curr->down;
        }
        return false;
    }

    // ২. ইনসার্ট অপারেশন
    void add(int num) {
        vector<SkipNode*> insertPoints;
        SkipNode* curr = head;
        
        // ১. প্রতিটি লেভেলে কোন নোডের পরে বসাতে হবে তা খুঁজে ভেক্টরে রাখা
        while (curr != nullptr) {
            while (curr->next != nullptr && curr->next->val < num) {
                curr = (SkipNode*)curr->next;
            }
            insertPoints.push_back(curr);
            curr = curr->down;
        }

        bool insertUp = true;
        SkipNode* downNode = nullptr;

        // ২. কয়েন টসের মাধ্যমে নিচে থেকে ওপরের দিকে নোড বসানো (Randomized Height)
        while (insertUp && !insertPoints.empty()) {
            SkipNode* prev = insertPoints.back();
            insertPoints.pop_back();

            SkipNode* newNode = new SkipNode(num);
            newNode->next = prev->next;
            prev->next = newNode;
            newNode->down = downNode;

            downNode = newNode; // পরবর্তী উপরের লেভেলের জন্য ডাউন পয়েন্টার সেট

            // ৫০% সম্ভাবনা পরবর্তী লেভেলে ওঠার
            insertUp = (rand() % 2 == 0);
        }

        // যদি সব লেভেল পার হয়েও ওপরের লেভেলে উঠতে হয় (নতুন লেভেল তৈরি)
        if (insertUp) {
            SkipNode* newHead = new SkipNode(-1);
            newHead->down = head;
            
            SkipNode* newNode = new SkipNode(num);
            newHead->next = newNode;
            newNode->down = downNode;
            
            head = newHead;
        }
    }

    // ৩. ডিলিট অপারেশন
    bool erase(int num) {
        SkipNode* curr = head;
        bool found = false;
        
        while (curr != nullptr) {
            while (curr->next != nullptr && curr->next->val < num) {
                curr = (SkipNode*)curr->next;
            }
            // যদি খুঁজে পাওয়া যায়
            if (curr->next != nullptr && curr->next->val == num) {
                found = true;
                SkipNode* temp = (SkipNode*)curr->next;
                curr->next = temp->next; // লিঙ্ক বাইপাস করা
                delete temp;             // মেমরি ডিলিট
            }
            curr = curr->down; // পরবর্তী নিচের লেভেলের নোড ডিলিট করতে নামা
        }
        return found;
    }
};

int main() {
    Skiplist sl;

    cout << "--- Testing Skiplist ---" << endl;
    sl.add(1);
    sl.add(2);
    sl.add(3);

    cout << "Search 0: " << (sl.search(0) ? "Found" : "Not Found") << " (Expected: Not Found)" << endl;
    cout << "Search 1: " << (sl.search(1) ? "Found" : "Not Found") << " (Expected: Found)" << endl;
    cout << "Search 3: " << (sl.search(3) ? "Found" : "Not Found") << " (Expected: Found)" << endl;

    cout << "\nErasing 1..." << endl;
    sl.erase(1);
    cout << "Search 1 after erase: " << (sl.search(1) ? "Found" : "Not Found") << " (Expected: Not Found)" << endl;

    return 0;
}





























/**
 * Topic: System Design - LeetCode 1206 (Design Skiplist)
 * File: 23_Design_Skiplist.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 1206 প্রবলেম। Skiplist হলো এমন একটি ডেটা স্ট্রাকচার যা লিঙ্কড লিস্টের (Linked List) ওপর ভিত্তি 
 * করে তৈরি, কিন্তু এটি বাইনারি সার্চ ট্রির মতো ও(লগ এন) বা O(log N) টাইমে সার্চ, ইনসার্ট এবং ডিলিট করতে পারে।
 * 
 * ইনহেরিটেন্স ডিজাইন:
 * ১. Base Class `Node`: সাধারণ লিঙ্কড লিস্টের নোড স্ট্রাকচার ধারণ করবে (শুধু `val` এবং `next` পয়েন্টার)।
 * ২. Derived Class `SkipNode : public Node`: সাধারণ নোডকে ইনহেরিট করে অতিরিক্ত `down` পয়েন্টার যুক্ত করবে 
 *    যাতে স্কিপ লিস্টের উচ্চতর লেভেল থেকে নিচের লেভেলে নামা যায়।
 */