#include <iostream>

using namespace std;


class Node {
public:
    int val;
    Node* prev;
    Node* next;
    Node(int v) : val(v), prev(nullptr), next(nullptr) {}
};

class MyLinkedList {
private:
    Node* head;
    Node* tail;
    int size;

public:
    MyLinkedList() {
        head = new Node(-1);
        tail = new Node(-1);
        head->next = tail;
        tail->prev = head;
        size = 0;
    }
    
    int get(int index) {
        if (index < 0 || index >= size) return -1;
        Node* curr = head->next;
        for (int i = 0; i < index; i++) {
            curr = curr->next;
        }
        return curr->val;
    }
    
    void addAtHead(int val) {
        addAtIndex(0, val);
    }
    
    void addAtTail(int val) {
        addAtIndex(size, val);
    }
    
    void addAtIndex(int index, int val) {
        if (index > size) return;
        if (index < 0) index = 0;
        
        Node* curr = head;
        for (int i = 0; i < index; i++) {
            curr = curr->next;
        }
        
        Node* newNode = new Node(val);
        Node* nextNode = curr->next;
        
        curr->next = newNode;
        newNode->prev = curr;
        newNode->next = nextNode;
        nextNode->prev = newNode;
        
        size++;
    }
    
    void deleteAtIndex(int index) {
        if (index < 0 || index >= size) return;
        
        Node* curr = head->next;
        for (int i = 0; i < index; i++) {
            curr = curr->next;
        }
        
        curr->prev->next = curr->next;
        curr->next->prev = curr->prev;
        
        delete curr;
        size--;
    }
};

int main() {
    return 0;
}




















/*
 * Problem: 707. Design Linked List (LeetCode Medium)
 * 
 * Approach & Intuition:
 * আমাদের নিজেদের একটি Singly অথবা Doubly Linked List তৈরি করতে হবে 
 * যেখানে get, addAtHead, addAtTail, addAtIndex, deleteAtIndex ফাংশনগুলো থাকবে।
 * 
 * Optimal Approach (Doubly Linked List with Dummy Head and Tail):
 * আমরা Doubly Linked List বানাব কারণ এতে delete এবং insert করা খুব সহজ (prev এবং next পয়েন্টার থাকে)।
 * দুটি Dummy Node (head এবং tail) রাখলে এজ কেস (edge cases) হ্যান্ডেল করা সোজা হয়।
 * 
 * Time Complexity: get/addAtIndex/deleteAtIndex -> O(n), addAtHead/addAtTail -> O(1)
 * Space Complexity: O(n)
 */