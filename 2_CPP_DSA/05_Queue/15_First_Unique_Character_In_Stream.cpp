#include <iostream>
#include <queue>
#include <vector>

using namespace std;


class StreamUnique {
private:
    vector<int> freq;
    queue<char> q;

public:
    StreamUnique() {
        freq.assign(26, 0); // 26 টি ইংরেজি অক্ষরের জন্য
    }
    
    char next(char c) {
        // ফ্রিকোয়েন্সি আপডেট এবং কিউতে অ্যাড
        freq[c - 'a']++;
        q.push(c);
        
        // কিউ এর সামনে যদি রিপিটেড ক্যারেক্টার থাকে, তবে তাদের বাদ দেওয়া
        while (!q.empty() && freq[q.front() - 'a'] > 1) {
            q.pop();
        }
        
        // কিউ খালি না থাকলে front ই হলো প্রথম ইউনিক ক্যারেক্টার
        if (!q.empty()) {
            return q.front();
        }
        
        return '#'; // যদি কোনো ইউনিক না থাকে
    }
};

int main() {
    StreamUnique* stream = new StreamUnique();
    cout << "Stream 'a': " << stream->next('a') << endl; // a
    cout << "Stream 'b': " << stream->next('b') << endl; // a
    cout << "Stream 'a': " << stream->next('a') << endl; // b
    cout << "Stream 'c': " << stream->next('c') << endl; // b
    cout << "Stream 'b': " << stream->next('b') << endl; // c
    
    delete stream;
    return 0;
}






















/*
 * Problem: First Unique Character in a Stream (Similar to LeetCode 387 / Coding Ninjas)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * ডেটা স্ট্রিমে এক এক করে ক্যারেক্টার আসবে। 
 * প্রতিটি ক্যারেক্টার আসার পর, ওই সময় পর্যন্ত স্ট্রিমের প্রথম ইউনিক (First non-repeating) ক্যারেক্টারটি কী, তা বের করতে হবে।
 * 
 * Optimal Approach (Queue + Frequency Array):
 * ১. একটি ফ্রিকোয়েন্সি (Frequency) অ্যারে রাখব যা প্রতিটি ক্যারেক্টারের কাউন্ট সেভ করবে।
 * ২. একটি Queue রাখব যা ক্যারেক্টারগুলো অর্ডার অনুযায়ী সেভ করবে।
 * ৩. নতুন ক্যারেক্টার আসলে তার ফ্রিকোয়েন্সি বাড়াব এবং Queue তে পুশ করব।
 * ৪. এরপর Queue এর front চেক করব। যদি front এ থাকা ক্যারেক্টারের ফ্রিকোয়েন্সি ১ এর বেশি হয় (অর্থাৎ সে আর ইউনিক নেই), 
 *    তবে তাকে পপ করে দেব। এভাবে যতক্ষণ ইউনিক কাউকে না পাচ্ছি পপ করতে থাকব।
 * ৫. Queue এর front ই হবে আমাদের প্রথম ইউনিক ক্যারেক্টার। Queue খালি হলে উত্তর হবে '#' বা -1।
 * 
 * Time Complexity: O(1) Amortized - প্রতিটি ক্যারেক্টারের জন্য।
 * Space Complexity: O(N) - Queue এর জন্য।
 */