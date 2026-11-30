#include <iostream>
#include <unordered_map>

using namespace std;

class LRUCache {
private:
    // ডাবলি লিঙ্কড লিস্টের নোড ডেফিনিশন
    struct Node {
        int key;
        int value;
        Node* prev;
        Node* next;
        
        Node(int k, int v) : key(k), value(v), prev(nullptr), next(nullptr) {}
    };

    int capacity;
    // দ্রুত ও সহজে নোড ইনসার্ট/ডিলিট করার জন্য ডামি হেড এবং টেইল ব্যবহার করছি
    Node* head;
    Node* tail;
    // key -> Node* ম্যাপিং
    unordered_map<int, Node*> cacheMap;

    // ১. কোনো নোডকে লিস্টের শুরুতে (Most Recent) নিয়ে আসা
    void insertToHead(Node* node) {
        node->next = head->next;
        node->next->prev = node;
        node->prev = head;
        head->next = node;
    }

    // ২. লিস্টের যেকোনো নোডকে রিমুভ করা
    void removeNode(Node* node) {
        Node* prevNode = node->prev;
        Node* nextNode = node->next;
        prevNode->next = nextNode;
        nextNode->prev = prevNode;
    }

    // ৩. কোনো নোড আপডেট বা অ্যাক্সেস হলে সেটিকে হেড-এ পাঠানো (Mark as Most Recent)
    void moveToHead(Node* node) {
        removeNode(node);
        insertToHead(node);
    }

public:
    LRUCache(int cap) {
        capacity = cap;
        head = new Node(-1, -1); // ডামি হেড
        tail = new Node(-1, -1); // ডামি টেইল
        head->next = tail;
        tail->prev = head;
    }

    // ডেস্ট্রাক্টর: ডাইনামিকালি বরাদ্দ করা সমস্ত নোডের মেমরি রিলিজ (মেমরি লিক প্রোটেকশন)
    ~LRUCache() {
        Node* curr = head;
        while (curr != nullptr) {
            Node* temp = curr->next;
            delete curr; // নোড ডিলিট
            curr = temp;
        }
        cout << "[LRUCache Destructor] DLL Nodes and dummy boundary memories successfully released." << endl;
    }

    int get(int key) {
        if (cacheMap.find(key) == cacheMap.end()) {
            return -1; // পাওয়া যায়নি
        }
        Node* node = cacheMap[key];
        moveToHead(node); // অ্যাক্সেস হয়েছে, তাই হেডে চলে যাবে
        return node->value;
    }

    void put(int key, int value) {
        // যদি কি-টি অলরেডি ক্যাশে থাকে
        if (cacheMap.find(key) != cacheMap.end()) {
            Node* node = cacheMap[key];
            node->value = value; // ভ্যালু আপডেট
            moveToHead(node);
        } else {
            // যদি নতুন কি হয় এবং ক্যাশ ফুল হয়ে যায়
            if (cacheMap.size() == capacity) {
                // টেইল এর আগের নোডটিই হলো Least Recently Used নোড
                Node* lruNode = tail->prev;
                cacheMap.erase(lruNode->key); // ম্যাপ থেকে ডিলিট
                removeNode(lruNode);          // লিস্ট থেকে রিমুভ
                delete lruNode;               // মেমরি ফ্রি
            }

            // নতুন নোড তৈরি ও যুক্ত করা
            Node* newNode = new Node(key, value);
            cacheMap[key] = newNode;
            insertToHead(newNode);
        }
    }
};

int main() {
    // ২ সাইজের LRU ক্যাশ তৈরি
    LRUCache cache(2);

    cout << "Putting keys (1, 10), (2, 20)..." << endl;
    cache.put(1, 10);
    cache.put(2, 20);

    cout << "Get Key 1: " << cache.get(1) << " (Expected: 10, Key 1 becomes Most Recent)" << endl;

    // ক্যাশ ফুল থাকায় ৩ পুট করলে ২ ডিলিট হবে (কারণ ২ Least Recent)
    cout << "Putting Key 3 (should evict Key 2)..." << endl;
    cache.put(3, 30); 

    cout << "Get Key 2: " << cache.get(2) << " (Expected: -1, evicted)" << endl;
    cout << "Get Key 1: " << cache.get(1) << " (Expected: 10)" << endl;

    // ক্যাশ ধ্বংস হওয়ার আগে ডেস্ট্রাক্টর কল হয়ে সব মেমরি রিলিজ হবে
    return 0;
}





























/**
 * Topic: Class Design - LeetCode 146 (LRU Cache)
 * File: 21_LRU_Cache_Design.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 146 (LRU Cache) প্রবলেম, যা FAANG (বিশেষ করে Amazon, Google, Facebook) ইন্টারভিউতে অন্যতম সর্বোচ্চ জিজ্ঞাসিত প্রশ্ন।
 * 
 * রুলস:
 * ১. LRU Cache (Least Recently Used Cache) এর একটি নির্দিষ্ট ক্যাপাসিটি থাকে।
 * ২. `get(key)`: কি-টি ক্যাশে থাকলে তার ভ্যালু রিটার্ন করবে, নতুবা -১। এটি ওই কি-টিকে "সবচেয়ে রিসেন্টলি ব্যবহৃত" (most recently used) হিসেবে চিহ্নিত করবে।
 * ৩. `put(key, value)`: নতুন জোড়া ক্যাশে ইনসার্ট করবে। ক্যাপাসিটি শেষ হয়ে গেলে, সবচেয়ে পুরোনো ব্যবহৃত কি-টি (least recently used) ক্যাশ থেকে ডিলিট বা এভিক্ট (evict) করবে।
 * 
 * অপ্টিমাইজড ডিজাইন (O(1) time complexity for both get and put):
 * - আমরা একটি ডাবলি লিঙ্কড লিস্ট (Doubly Linked List - DLL) নেব যা ক্যাশের আইটেমগুলোর ক্রম (recentness) বজায় রাখবে। 
 *   লিস্টের মাথা (Head) হবে Most Recent, আর লেজ (Tail) হবে Least Recent।
 * - একটি হ্যাশ ম্যাপ (`std::unordered_map`) ব্যবহার করব যা Key থেকে DLL এর Node এর অ্যাড্রেস ম্যাপ করবে।
 * - ডেস্ট্রাক্টর রোল (Destructor Role): ডাবলি লিঙ্কড লিস্টের সব নোড হিপ মেমরিতে ডাইনামিকালি তৈরি হয়। 
 *   তাই ক্যাশ অবজেক্ট ধ্বংস হওয়ার সময় মেমরি লিক এড়াতে ডেস্ট্রাক্টরে লুপ চালিয়ে সমস্ত নোড `delete` করতে হবে।
 */