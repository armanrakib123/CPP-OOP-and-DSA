#include <iostream>
#include <vector>

using namespace std;


class AdvancedHitCounter {
private:
    vector<int> times;
    vector<int> hits;

public:
    AdvancedHitCounter() {
        times.assign(300, 0);
        hits.assign(300, 0);
    }
    
    void hit(int timestamp) {
        int index = timestamp % 300; // ৩০০ সাইজের রাউন্ড ইনডেক্স
        
        if (times[index] != timestamp) {
            // নতুন টাইম আসলে আগের পুরনো ডেটা ওভাররাইট করে দেওয়া
            times[index] = timestamp;
            hits[index] = 1;
        } else {
            // একই টাইম হলে কাউন্ট বাড়ানো
            hits[index]++;
        }
    }
    
    int getHits(int timestamp) {
        int totalHits = 0;
        for (int i = 0; i < 300; i++) {
            // যদি ইনডেক্সের টাইমটি গত ৩০০ সেকেন্ডের ভেতরে থাকে, তবে তার হিটগুলো যোগ করা
            if (timestamp - times[i] < 300) {
                totalHits += hits[i];
            }
        }
        return totalHits;
    }
};

int main() {
    AdvancedHitCounter* hc = new AdvancedHitCounter();
    hc->hit(1);
    hc->hit(1); // Multiple hits at same time
    hc->hit(2);
    cout << "Hits at 4: " << hc->getHits(4) << endl;     // Output: 3
    hc->hit(300);
    cout << "Hits at 301: " << hc->getHits(301) << endl; // Output: 2 (timestamps 1 are dropped)
    
    delete hc;
    return 0;
}
























/*
 * Problem: 362. Design Hit Counter (LeetCode Medium / Premium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আগের সমস্যাটির একটি অ্যাডভান্সড ভার্সন। 
 * যদি একই সময়ে (same timestamp) লক্ষ লক্ষ হিট আসে, তবে Queue দিয়ে করলে অনেক মেমরি (O(N) Space) লাগবে।
 * 
 * Optimal Approach (Fixed Array of Size 300):
 * যেহেতু আমরা শুধু গত ৩০০ সেকেন্ডের হিট কাউন্ট করতে চাই, আমরা ৩০০ সাইজের দুটি Array নিতে পারি।
 * ১. `times`: এটি সেভ রাখবে যে ওই ইনডেক্সে কোন timestamp এর ডেটা আছে।
 * ২. `hits`: এটি সেভ রাখবে যে ওই timestamp এ কতগুলো হিট হয়েছে।
 * 
 * যখন নতুন timestamp আসবে, আমরা মডুলো (Modulo) অপারেশন `timestamp % 300` করে ইনডেক্স বের করব।
 * - যদি ওই ইনডেক্সের টাইম বর্তমান টাইমের সমান হয়, তবে ওই হিটের কাউন্ট বাড়াব।
 * - যদি সমান না হয় (তার মানে আগের কোনো পুরনো রাউন্ডের টাইম), তবে আমরা টাইম আপডেট করে হিট কাউন্ট ১ করে দেব।
 * 
 * Time Complexity: O(1) for hit, O(300) -> O(1) for getHits
 * Space Complexity: O(300) -> O(1) Constant Space!
 */