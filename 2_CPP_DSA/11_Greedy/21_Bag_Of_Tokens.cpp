#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    int bagOfTokensScore(vector<int>& tokens, int power) {
        sort(tokens.begin(), tokens.end());
        
        int left = 0;
        int right = tokens.size() - 1;
        int score = 0;
        int max_score = 0;
        
        while (left <= right) {
            // ১. Face-up (স্কোর বাড়ানো)
            if (power >= tokens[left]) {
                power -= tokens[left];
                score++;
                left++;
                max_score = max(max_score, score);
            } 
            // ২. Face-down (পাওয়ার বাড়ানো)
            else if (score > 0) {
                power += tokens[right];
                score--;
                right--;
            } 
            // ৩. কিছুই করার না থাকলে
            else {
                break;
            }
        }
        
        return max_score;
    }
};

int main() {
    vector<int> tokens = {100, 200, 300, 400};
    int power = 200;
    
    Solution sol;
    cout << "Max Score: " << sol.bagOfTokensScore(tokens, power) << endl; 
    // Output: 2 
    // (Play 100 face-up -> score=1, power=100. Play 400 face-down -> score=0, power=500. Play 200 face-up -> score=1, power=300. Play 300 face-up -> score=2)
    
    return 0;
}

























/*
 * Problem: 948. Bag of Tokens (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আপনার কাছে কিছু টোকেন এবং একটি পাওয়ার (power) আছে। শুরুতে স্কোর (score) 0।
 * আপনি একটি টোকেন দিয়ে দুই ধরনের কাজ করতে পারেন:
 * ১. Face-up: যদি আপনার power >= token[i] হয়, তবে ওই টোকেন খরচ করে আপনি 1 স্কোর পাবেন। (Power কমবে, Score বাড়বে)।
 * ২. Face-down: যদি আপনার score >= 1 হয়, তবে আপনি 1 স্কোর খরচ করে ওই টোকেনের সমপরিমাণ power পেতে পারেন। (Score কমবে, Power বাড়বে)।
 * লক্ষ্য হলো সর্বোচ্চ স্কোর করা।
 * 
 * Optimal Approach (Greedy + Two Pointers):
 * ১. টোকেনগুলোকে ছোট থেকে বড় সর্ট করব। 
 * ২. যখন আমরা স্কোর পেতে চাই (Face-up), তখন সবচেয়ে ছোট টোকেন ব্যবহার করব (যাতে কম পাওয়ার খরচ হয়)। -> `left` পয়েন্টার।
 * ৩. যখন আমরা পাওয়ার পেতে চাই (Face-down), তখন সবচেয়ে বড় টোকেন ব্যবহার করব (যাতে বেশি পাওয়ার পাওয়া যায়)। -> `right` পয়েন্টার।
 * ৪. আমরা যতক্ষণ পারি ছোট টোকেন দিয়ে স্কোর বাড়াব। 
 * ৫. যখন আর পারব না, তখন একটি স্কোর খরচ করে সবচেয়ে বড় টোকেন থেকে পাওয়ার নেব (যদি `left < right` হয়)।
 * ৬. এই প্রক্রিয়ায় যে ম্যাক্সিমাম স্কোর পাব, তা `max_score` এ রাখব।
 * 
 * Time Complexity: O(N log N) - সর্টিং এর জন্য।
 * Space Complexity: O(1)
 */