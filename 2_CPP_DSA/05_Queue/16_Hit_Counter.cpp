#include <iostream>
#include <queue>

using namespace std;


class HitCounter {
private:
    queue<int> hits;

public:
    HitCounter() {
        // Constructor
    }
    
    // নতুন হিট অ্যাড করা
    void hit(int timestamp) {
        hits.push(timestamp);
    }
    
    // গত ৩০০ সেকেন্ডের হিট সংখ্যা বের করা
    int getHits(int timestamp) {
        // উইন্ডোর বাইরের (পুরনো) হিটগুলো মুছে ফেলা
        while (!hits.empty() && timestamp - hits.front() >= 300) {
            hits.pop();
        }
        return hits.size();
    }
};

int main() {
    HitCounter* hc = new HitCounter();
    hc->hit(1);
    hc->hit(2);
    hc->hit(3);
    cout << "Hits at 4: " << hc->getHits(4) << endl;     // Output: 3
    hc->hit(300);
    cout << "Hits at 300: " << hc->getHits(300) << endl; // Output: 4
    cout << "Hits at 301: " << hc->getHits(301) << endl; // Output: 3 (timestamp 1 is dropped)
    
    delete hc;
    return 0;
}






















/*
 * Problem: Basic Hit Counter implementation (Conceptual)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * এটি 362. Design Hit Counter এর একটি বেসিক ভার্সন।
 * আমাদের এমন একটি কাউন্টার বানাতে হবে যা গত ৫ মিনিটে (৩০০ সেকেন্ডে) কতগুলো হিট (hit) হয়েছে তা কাউন্ট করবে।
 * 
 * Optimal Approach (Using Queue):
 * আমরা একটি Queue ব্যবহার করব। 
 * যখনই কোনো হিট আসবে (timestamp), আমরা সেটি Queue তে পুশ করব।
 * যখন হিটের সংখ্যা জানতে চাওয়া হবে (`getHits`), আমরা Queue এর সামনের দিক থেকে এমন সব হিট মুছে ফেলব 
 * যেগুলোর সময়কাল `বর্তমান সময় - 300` এর সমান বা ছোট (অর্থাৎ ৩০০ সেকেন্ডের পুরনো)।
 * শেষে Queue এর সাইজটাই হবে মোট হিট।
 * 
 * Time Complexity: O(1) Amortized
 * Space Complexity: O(N)
 */