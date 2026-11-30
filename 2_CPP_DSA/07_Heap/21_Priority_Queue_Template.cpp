#include <iostream>
#include <queue>
#include <vector>

using namespace std;



// কাস্টম ডেটা স্ট্রাকচার
struct Student {
    string name;
    int marks;
    
    Student(string n, int m) : name(n), marks(m) {}
};

// কাস্টম কম্প্যারেটর: আমরা চাই যার মার্কস কম সে সবার উপরে থাকুক (Min-Heap based on marks)
struct CompareStudent {
    bool operator()(const Student& s1, const Student& s2) {
        return s1.marks > s2.marks;
    }
};

int main() {
    cout << "--- 1. Max-Heap (Default) ---" << endl;
    priority_queue<int> maxHeap;
    maxHeap.push(10);
    maxHeap.push(30);
    maxHeap.push(20);
    cout << "Max-Heap Top: " << maxHeap.top() << endl; // Output: 30
    
    cout << "\n--- 2. Min-Heap ---" << endl;
    priority_queue<int, vector<int>, greater<int>> minHeap;
    minHeap.push(10);
    minHeap.push(30);
    minHeap.push(20);
    cout << "Min-Heap Top: " << minHeap.top() << endl; // Output: 10
    
    cout << "\n--- 3. Custom Priority Queue (Objects) ---" << endl;
    priority_queue<Student, vector<Student>, CompareStudent> customHeap;
    customHeap.push(Student("Alice", 85));
    customHeap.push(Student("Bob", 95));
    customHeap.push(Student("Charlie", 70));
    
    cout << "Student with lowest marks: " << customHeap.top().name << " (" << customHeap.top().marks << ")" << endl;
    // Output: Charlie (70)
    
    return 0;
}



















/*
 * Topic: Priority Queue / Heap Master Template in C++
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * C++ এ হিপ (Heap) ডেটা স্ট্রাকচার ইমপ্লিমেন্ট করার জন্য `std::priority_queue` ব্যবহার করা হয়।
 * এটি বাই ডিফল্ট একটি Max-Heap হিসেবে কাজ করে, অর্থাৎ সবচেয়ে বড় উপাদানটি সবসময় সবার উপরে (top) থাকে।
 * Min-Heap তৈরি করতে হলে আমাদের একটি কাস্টম কম্প্যারেটর `std::greater<T>` পাস করতে হয়।
 * 
 * এই টেমপ্লেটটি C++ এ হিপের সকল কমন ব্যবহার কভার করে:
 * ১. Max-Heap (Default)
 * ২. Min-Heap
 * ৩. Custom Comparator Heap (For Pairs/Structs)
 */