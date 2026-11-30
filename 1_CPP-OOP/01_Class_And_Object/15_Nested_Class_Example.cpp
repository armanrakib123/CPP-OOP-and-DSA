#include <iostream>

using namespace std;

class LinkedList {
public:
    class Node {
    public:
        int data;
        Node* next;

        Node(int val) {
            data = val;
            next = nullptr;
        }
    };

    Node* head = nullptr; 

    void insert(int val) {
        Node* newNode = new Node(val); 
        if (head == nullptr) {
            head = newNode;
            return;
        }
        Node* temp = head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newNode;
    }

    void displayList() {
        Node* temp = head;
        cout << "Linked List: ";
        while (temp != nullptr) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "NULL" << endl;
    }

    ~LinkedList() {
        Node* current = head;
        while (current != nullptr) {
            Node* nextNode = current->next;
            delete current; 
            current = nextNode;
        }
        cout << "Memory cleaned up for LinkedList." << endl;
    }
};

int main() {
    LinkedList list;
    list.insert(10);
    list.insert(20);
    list.insert(30);

    list.displayList();

    LinkedList::Node* standaloneNode = new LinkedList::Node(100);
    cout << "Standalone Node data: " << standaloneNode->data << endl;

    delete standaloneNode; // মেমরি পরিষ্কার করা হলো
    return 0;
}






























/**
 * Topic: Nested Class (Public helper class)
 * File: 15_Nested_Class_Example.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * যখন একটি Class অন্য আরেকটি Class এর ভেতরে ডিফাইন করা হয়, তখন তাকে Nested Class বলা হয়।
 * 
 * কেন ব্যবহার করব?
 * ১. লজিক্যাল গ্রুপিং: যদি কোনো ক্লাস শুধুমাত্র অন্য আরেকটি ক্লাসের সাহায্যকারী (Helper) হিসেবে কাজ করে, 
 *    তবে তাকে বাইরে না রেখে ভেতরে ডিফাইন করা ভালো।
 * ২. নেমস্পেস ক্লিয়ারিং: গ্লোবাল স্কোপে অপ্রয়োজনীয় ক্লাসের নাম ভিড় করে না।
 * 
 * এই ফাইলে আমরা একটি 'LinkedList' ক্লাসের ভেতরে public nested 'Node' ক্লাস দেখব। 
 * এটি একটি ডেটা স্ট্রাকচার তৈরির বাস্তব উদাহরণ যা FAANG ইন্টারভিউতে অত্যন্ত সাধারণ।
 */