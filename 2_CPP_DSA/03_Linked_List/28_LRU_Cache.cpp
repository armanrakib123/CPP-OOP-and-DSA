#include <iostream>
#include <unordered_map>

using namespace std;

class Node {
public:
    int key, val;
    Node* prev;
    Node* next;
    Node(int k, int v) : key(k), val(v), prev(nullptr), next(nullptr) {}
};

class LRUCache {
private:
    int capacity;
    unordered_map<int, Node*> map;
    Node* head;
    Node* tail;
    
    // নোড লিস্ট থেকে মুছে ফেলা
    void removeNode(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }
    
    // নোড লিস্টের শুরুতে (head এর পরে) যুক্ত করা
    void addNode(Node* node) {
        node->next = head->next;
        node->next->prev = node;
        node->prev = head;
        head->next = node;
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
        if (map.find(key) != map.end()) {
            Node* resNode = map[key];
            int res = resNode->val;
            
            // যেহেতু এটি ব্যবহৃত হলো, তাই একে ডিলিট করে আবার শুরুতে যুক্ত করি
            removeNode(resNode);
            addNode(resNode);
            
            return res;
        }
        return -1;
    }
    
    void put(int key, int value) {
        if (map.find(key) != map.end()) {
            // যদি আগে থেকেই থাকে, তবে ভ্যালু আপডেট করে শুরুতে আনি
            Node* existingNode = map[key];
            existingNode->val = value;
            removeNode(existingNode);
            addNode(existingNode);
        } else {
            // যদি নতুন হয়
            if (map.size() == capacity) {
                // সবচেয়ে পুরনো (tail এর আগের) নোড মুছে ফেলি
                Node* lru = tail->prev;
                map.erase(lru->key);
                removeNode(lru);
                delete lru;
            }
            Node* newNode = new Node(key, value);
            map[key] = newNode;
            addNode(newNode);
        }
    }
};

int main() {
    return 0;
}

























/*
 * Problem: 146. LRU Cache (LeetCode Medium/Hard)
 * 
 * Approach & Intuition:
 * Least Recently Used (LRU) Cache বানাতে হবে। 
 * এর সাইজ (capacity) ফিক্সড থাকবে। যদি ক্যাপাসিটি ফুল হয়ে যায়, 
 * তবে সবচেয়ে কম ব্যবহৃত (least recently used) আইটেমটি ডিলিট করতে হবে।
 * get এবং put অপারেশনগুলো O(1) টাইমে হতে হবে।
 * 
 * Optimal Approach (Hash Map + Doubly Linked List):
 * Hash Map ব্যবহার করে O(1) টাইমে ডেটা খুঁজব।
 * Doubly Linked List ব্যবহার করে কোন ডেটা কখন ব্যবহৃত হয়েছে তার ট্র্যাক রাখব।
 * সম্প্রতি ব্যবহৃত ডেটা লিস্টের শুরুতে (head এর পরে) থাকবে 
 * এবং সবচেয়ে পুরনো ডেটা লিস্টের শেষে (tail এর আগে) থাকবে।
 * 
 * Time Complexity: O(1) for both get and put.
 * Space Complexity: O(capacity)
 */