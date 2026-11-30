#include <iostream>
#include <unordered_map>

using namespace std;



class LRUCache {
private:
    struct Node {
        int key;
        int val;
        Node* prev;
        Node* next;
        Node(int k, int v) : key(k), val(v), prev(nullptr), next(nullptr) {}
    };
    
    int capacity;
    unordered_map<int, Node*> cacheMap;
    Node* head;
    Node* tail;
    
    // নোডকে head এর ঠিক পরে (MRU পজিশনে) যুক্ত করা
    void addNode(Node* node) {
        node->next = head->next;
        node->prev = head;
        head->next->prev = node;
        head->next = node;
    }
    
    // নোডকে তার বর্তমান পজিশন থেকে মুছে ফেলা
    void removeNode(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

public:
    LRUCache(int cap) {
        capacity = cap;
        head = new Node(-1, -1);
        tail = new Node(-1, -1);
        head->next = tail;
        tail->prev = head;
    }
    
    int get(int key) {
        if (cacheMap.find(key) != cacheMap.end()) {
            Node* resNode = cacheMap[key];
            // যেহেতু এটি এখন ব্যবহৃত হলো, এটিকে MRU (head এর কাছে) নিয়ে যাও
            removeNode(resNode);
            addNode(resNode);
            return resNode->val;
        }
        return -1;
    }
    
    void put(int key, int value) {
        // যদি আগে থেকেই থাকে
        if (cacheMap.find(key) != cacheMap.end()) {
            Node* existingNode = cacheMap[key];
            existingNode->val = value; // আপডেট
            // MRU তে নিয়ে যাও
            removeNode(existingNode);
            addNode(existingNode);
        } else {
            // যদি নতুন নোড হয় এবং ক্যাপাসিটি ফুল হয়ে যায়
            if (cacheMap.size() == capacity) {
                // LRU (tail এর ঠিক আগের) নোড ডিলিট করো
                Node* lruNode = tail->prev;
                cacheMap.erase(lruNode->key);
                removeNode(lruNode);
                delete lruNode;
            }
            // নতুন নোড তৈরি এবং MRU তে ইনসার্ট
            Node* newNode = new Node(key, value);
            cacheMap[key] = newNode;
            addNode(newNode);
        }
    }
};

int main() {
    LRUCache* lRUCache = new LRUCache(2);
    lRUCache->put(1, 1); // cache: {1=1}
    lRUCache->put(2, 2); // cache: {1=1, 2=2}
    cout << "Get 1: " << lRUCache->get(1) << endl; // Output: 1 (MRU is now 1)
    lRUCache->put(3, 3); // LRU 2 is evicted. cache: {1=1, 3=3}
    cout << "Get 2: " << lRUCache->get(2) << endl; // Output: -1 (Not found)
    lRUCache->put(4, 4); // LRU 1 is evicted. cache: {4=4, 3=3}
    cout << "Get 1: " << lRUCache->get(1) << endl; // Output: -1
    cout << "Get 3: " << lRUCache->get(3) << endl; // Output: 3
    cout << "Get 4: " << lRUCache->get(4) << endl; // Output: 4
    
    delete lRUCache;
    return 0;
}






















/*
 * Problem: 146. LRU Cache (LeetCode Medium) - **FAANG's Most Asked Design Question**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আপনাকে একটি LRU (Least Recently Used) Cache বানাতে হবে যার সাইজ বা ক্যাপাসিটি ফিক্সড।
 * - `get(key)`: যদি key থাকে, তবে value রিটার্ন করবে। সাথে সাথে এটি "Most Recently Used" (MRU) হয়ে যাবে।
 * - `put(key, value)`: নতুন key-value পেয়ার ইনসার্ট করবে। 
 *   যদি ক্যাপাসিটি ফুল হয়ে যায়, তবে "Least Recently Used" (LRU) উপাদানটি রিমুভ করে নতুনটি ঢোকাবে।
 * শর্ত: `get` এবং `put` উভয়ই O(1) টাইমে কাজ করতে হবে!
 * 
 * Optimal Approach (Doubly Linked List + Hash Map):
 * O(1) এ কোনো উপাদান মুছতে বা সরাতে হলে Doubly Linked List (DLL) সবচেয়ে সেরা। 
 * আর O(1) এ কোনো উপাদান খুঁজতে Hash Map সেরা। 
 * তাই আমরা দুটোর মিশ্রণ ব্যবহার করব!
 * 
 * ১. DLL: 
 *    - `head` (MRU - Most Recently Used) এর দিকে থাকবে।
 *    - `tail` (LRU - Least Recently Used) এর দিকে থাকবে।
 *    (কোড সহজ করার জন্য head এবং tail নামে দুটি ডামি নোড রাখব)।
 * ২. Hash Map: `{key : Node*}` সেভ করবে। যাতে O(1) এ নোডের অ্যাড্রেস পেয়ে যাই।
 * 
 * Time Complexity: `get` O(1), `put` O(1)
 * Space Complexity: O(Capacity)
 */