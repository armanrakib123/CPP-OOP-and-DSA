#include <iostream>
#include <vector>
#include <list>

using namespace std;


class MyHashSet {
private:
    static const int SIZE = 1000; // প্রাইম নাম্বার ব্যবহার করা ভালো (যেমন 997)
    vector<list<int>> buckets;
    
    int getHash(int key) {
        return key % SIZE;
    }

public:
    MyHashSet() {
        buckets.resize(SIZE);
    }
    
    void add(int key) {
        int hash = getHash(key);
        // যদি আগে থেকেই থাকে, তবে আর যোগ করব না
        for (int k : buckets[hash]) {
            if (k == key) return;
        }
        buckets[hash].push_back(key);
    }
    
    void remove(int key) {
        int hash = getHash(key);
        // C++ লিস্টে remove() মেথড দিয়ে সরাসরি ভ্যালু ডিলিট করা যায়
        buckets[hash].remove(key);
    }
    
    bool contains(int key) {
        int hash = getHash(key);
        for (int k : buckets[hash]) {
            if (k == key) return true;
        }
        return false;
    }
};

int main() {
    MyHashSet* obj = new MyHashSet();
    obj->add(1);
    obj->add(2);
    cout << "Contains 1? " << (obj->contains(1) ? "Yes" : "No") << endl; // Output: Yes
    cout << "Contains 3? " << (obj->contains(3) ? "Yes" : "No") << endl; // Output: No
    obj->add(2);
    cout << "Contains 2? " << (obj->contains(2) ? "Yes" : "No") << endl; // Output: Yes
    obj->remove(2);
    cout << "Contains 2 after remove? " << (obj->contains(2) ? "Yes" : "No") << endl; // Output: No
    
    delete obj;
    return 0;
}





















/*
 * Problem: 705. Design HashSet (LeetCode Easy) - **FAANG Core Architecture**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আপনাকে একটি কাস্টম HashSet ডিজাইন করতে হবে (কোনো বিল্ট-ইন লাইব্রেরি ছাড়া)। 
 * HashSet এ `add(key)`, `contains(key)`, এবং `remove(key)` মেথড থাকবে। 
 * সেটে ডুপ্লিকেট ভ্যালু থাকতে পারবে না।
 * 
 * Optimal Approach (Array of Linked Lists / Chaining):
 * এটি হুবহু `Design HashMap` এর মতোই। 
 * পার্থক্য শুধু এখানে কোনো `Value` নেই, শুধুমাত্র `Key` (অর্থাৎ ডেটা নিজেই Key) স্টোর করতে হবে। 
 * 
 * ১. Hash Function: `hash = key % SIZE`
 * ২. বাকেট (Buckets): একটি `vector<list<int>>` ব্যবহার করব।
 * ৩. `add`: হ্যাশ বের করে লিস্টে খুঁজব। যদি আগে থেকেই থাকে তবে কিছুই করব না। না থাকলে শেষে পুশ করব।
 * ৪. `contains`: লিস্টে খুঁজব। পেলে True, না পেলে False।
 * ৫. `remove`: লিস্ট থেকে উপাদানটি ডিলিট করে দেব।
 * 
 * Time Complexity: O(N/K) - (গড়ে O(1))
 * Space Complexity: O(M) - যেখানে M হলো সেভ করা ডেটার সংখ্যা।
 */