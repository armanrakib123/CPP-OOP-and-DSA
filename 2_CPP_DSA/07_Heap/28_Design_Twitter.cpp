#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <queue>

using namespace std;


class Twitter {
private:
    int timeCount;
    // Map of user to their tweets {time, tweetId}
    unordered_map<int, vector<pair<int, int>>> tweets;
    // Map of user to their followees (Set is used for quick follow/unfollow and uniqueness)
    unordered_map<int, unordered_set<int>> following;

public:
    Twitter() {
        timeCount = 0;
    }
    
    void postTweet(int userId, int tweetId) {
        tweets[userId].push_back({timeCount++, tweetId});
    }
    
    vector<int> getNewsFeed(int userId) {
        // Max-Heap to get the most recent tweets
        priority_queue<pair<int, int>> maxHeap; // {time, tweetId}
        
        // নিজের টুইটগুলো হিপে দেওয়া
        for (auto& t : tweets[userId]) {
            maxHeap.push(t);
        }
        
        // ফলো করা ইউজারদের টুইটগুলো হিপে দেওয়া
        for (int followeeId : following[userId]) {
            for (auto& t : tweets[followeeId]) {
                maxHeap.push(t);
            }
        }
        
        // শীর্ষ ১০টি টুইট বের করা
        vector<int> feed;
        int count = 0;
        while (!maxHeap.empty() && count < 10) {
            feed.push_back(maxHeap.top().second); // tweetId
            maxHeap.pop();
            count++;
        }
        
        return feed;
    }
    
    void follow(int followerId, int followeeId) {
        if (followerId != followeeId) {
            following[followerId].insert(followeeId);
        }
    }
    
    void unfollow(int followerId, int followeeId) {
        following[followerId].erase(followeeId);
    }
};

int main() {
    Twitter* twitter = new Twitter();
    
    twitter->postTweet(1, 5); // User 1 posts tweet 5
    
    vector<int> feed = twitter->getNewsFeed(1);
    cout << "Feed User 1: " << feed[0] << endl; // Output: 5
    
    twitter->follow(1, 2);    // User 1 follows User 2
    twitter->postTweet(2, 6); // User 2 posts tweet 6
    
    feed = twitter->getNewsFeed(1);
    cout << "Feed User 1 after following: " << feed[0] << ", " << feed[1] << endl; // Output: 6, 5 (recent first)
    
    twitter->unfollow(1, 2);  // User 1 unfollows User 2
    feed = twitter->getNewsFeed(1);
    cout << "Feed User 1 after unfollowing: " << feed[0] << endl; // Output: 5
    
    delete twitter;
    return 0;
}























/*
 * Problem: 355. Design Twitter (LeetCode Medium) - **FAANG System Design Prototype**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * টুইটারের কোর ফিচারগুলো ইমপ্লিমেন্ট করতে হবে: 
 * ১. টুইট করা (postTweet)
 * ২. নিউজ ফিড দেখা (getNewsFeed) - নিজের এবং ফলো করা ইউজারদের মিলে সাম্প্রতিক (recent) ১০টি টুইট দেখাতে হবে।
 * ৩. ফলো করা (follow)
 * ৪. আনফলো করা (unfollow)
 * 
 * Optimal Approach (Hash Maps + Max-Heap):
 * - `timeCount`: গ্লোবাল টাইমার যা প্রতি টুইটের সাথে বাড়বে (সাম্প্রতিক টুইট খুঁজতে)।
 * - `tweets` ম্যাপ: `UserId -> List of {time, tweetId}`
 * - `following` ম্যাপ: `UserId -> Set of followeeIds`
 * 
 * নিউজ ফিড জেনারেট করা:
 * এটি মূলত "Merge K Sorted Lists" এর মতো। আমরা ইউজার এবং তার ফলো করা সবার টুইটগুলো একসাথে করে 
 * সময়ের ভিত্তিতে (timestamp) একটি Max-Heap এ সাজাব। তারপর হিপ থেকে প্রথম ১০টি (সাম্প্রতিক) টুইট বের করব।
 * 
 * Time Complexity: getNewsFeed -> O(N log(10)) বা O(N) যেখানে N হলো মোট টুইট সংখ্যা।
 * Space Complexity: O(U + T) - Users and Tweets.
 */