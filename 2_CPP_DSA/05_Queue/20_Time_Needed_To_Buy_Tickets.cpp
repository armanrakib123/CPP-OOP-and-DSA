#include <iostream>
#include <vector>
#include <queue>

using namespace std;


class Solution {
public:
    int timeRequiredToBuy(vector<int>& tickets, int k) {
        int totalTime = 0;
        int targetTickets = tickets[k];
        
        for (int i = 0; i < tickets.size(); i++) {
            if (i <= k) {
                // সামনের বা সমান পজিশনে থাকা ব্যক্তিরা সর্বোচ্চ targetTickets পরিমাণ টিকিট কেনার সুযোগ পাবে
                totalTime += min(tickets[i], targetTickets);
            } else {
                // পেছনের ব্যক্তিরা targetTickets এর চেয়ে ১টি কম টিকিট কেনার সুযোগ পাবে
                totalTime += min(tickets[i], targetTickets - 1);
            }
        }
        
        return totalTime;
    }
};

int main() {
    Solution sol;
    vector<int> tickets = {2, 3, 2};
    int k = 2;
    cout << "Time needed: " << sol.timeRequiredToBuy(tickets, k) << endl; // Output: 6
    return 0;
}
























/*
 * Problem: 2073. Time Needed to Buy Tickets (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি লাইনে (Queue) কিছু লোক দাঁড়িয়ে আছে টিকিট কেনার জন্য। 
 * অ্যারেতে বলা আছে কার কতটি টিকিট লাগবে। এক সেকেন্ডে একজন মাত্র ১টি টিকিট কিনতে পারে 
 * এবং তারপর সে আবার লাইনের পেছনে গিয়ে দাঁড়ায় (যদি তার আরও টিকিট লাগে)।
 * আমাদের বের করতে হবে যে 'k' নম্বর পজিশনে থাকা ব্যক্তির সব টিকিট কিনতে মোট কত সেকেন্ড লাগবে।
 * 
 * Optimal Approach (Mathematical / One Pass):
 * যদিও এটি Queue এর সিমুলেশন প্রবলেম, এটি সিমুলেট (O(N*M)) না করে O(N) টাইমে অঙ্ক কষে বের করা যায়।
 * ১. যে লোকগুলো 'k' এর সামনে (0 থেকে k) আছে: 
 *    তারা k এর ব্যক্তির সমান অথবা তার চেয়ে কম টিকিট কিনবে। তাই min(tickets[i], tickets[k]) সেকেন্ড লাগবে।
 * ২. যে লোকগুলো 'k' এর পেছনে (k+1 থেকে শেষে) আছে: 
 *    তারা k এর ব্যক্তির চেয়ে ১টি টিকিট কম কেনার সুযোগ পাবে (কারণ k এর টিকিট কেনা হলে আমরা গেম শেষ করে দেব)।
 *    তাই min(tickets[i], tickets[k] - 1) সেকেন্ড লাগবে।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(1)
 */