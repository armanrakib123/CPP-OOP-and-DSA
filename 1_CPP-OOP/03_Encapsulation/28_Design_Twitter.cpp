#include <iostream>
#include <vector>
#include <unordered_map>
#include <set>

using namespace std;

class Twitter {
private:
    // গ্লোবাল টুইট টাইমলাইন (Chronological order এ স্টোর হবে)
    vector<pair<int, int>> tweets; 
    
    // ইউজার টু ফলোয়ার্স গ্রাফ (userId -> set of followeeIds)
    unordered_map<int, set<int>> followers;

public:
    Twitter() {}

    // ১. টুইট পোস্ট করা
    void postTweet(int userId, int tweetId) {
        tweets.push_back({userId, tweetId});
        cout << "[System] User " << userId << " posted Tweet " << tweetId << endl;
    }

    // ২. নিউজ ফিড দেখা (সর্বোচ্চ ১০টি সাম্প্রতিক টুইট)
    vector<int> getNewsFeed(int userId) {
        vector<int> feed;
        int count = 0;
        
        // ভেক্টরের শেষ থেকে শুরু করব (কারণ শেষের গুলো সবচেয়ে নতুন)
        for (int i = tweets.size() - 1; i >= 0 && count < 10; i--) {
            int authorId = tweets[i].first;
            int tweetId = tweets[i].second;

            // যদি টুইটটি নিজের হয় অথবা আমি যাকে ফলো করি তার হয়
            if (authorId == userId || followers[userId].count(authorId)) {
                feed.push_back(tweetId);
                count++;
            }
        }
        return feed;
    }

    // ৩. কাউকে ফলো করা
    void follow(int followerId, int followeeId) {
        if (followerId != followeeId) { // নিজেকে ফলো করা অর্থহীন
            followers[followerId].insert(followeeId);
            cout << "[System] User " << followerId << " is now following User " << followeeId << endl;
        }
    }

    // ৪. কাউকে আনফলো করা
    void unfollow(int followerId, int followeeId) {
        followers[followerId].erase(followeeId);
        cout << "[System] User " << followerId << " unfollowed User " << followeeId << endl;
    }
};

int main() {
    Twitter t;

    // ইউজার ১ একটি টুইট করল (টুইট আইডি ৫)
    t.postTweet(1, 5);
    
    // ইউজার ১ এর নিউজ ফিড (Expected: 5)
    cout << "User 1 Feed: ";
    for (int id : t.getNewsFeed(1)) cout << id << " ";
    cout << endl;

    // ইউজার ১ ইউজার ২ কে ফলো করল
    t.follow(1, 2);

    // ইউজার ২ একটি টুইট করল (টুইট আইডি ৬)
    t.postTweet(2, 6);

    // ইউজার ১ এর নিউজ ফিড (Expected: 6 5) (নতুনটা আগে)
    cout << "User 1 Feed: ";
    for (int id : t.getNewsFeed(1)) cout << id << " ";
    cout << endl;

    // ইউজার ১ ইউজার ২ কে আনফলো করল
    t.unfollow(1, 2);

    // ইউজার ১ এর নিউজ ফিড এখন (Expected: 5)
    cout << "User 1 Feed: ";
    for (int id : t.getNewsFeed(1)) cout << id << " ";
    cout << endl;

    return 0;
}


































/**
 * Topic: System Design - LeetCode 355 (Design Twitter)
 * File: 28_Design_Twitter.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 355 (Design Twitter) প্রবলেম।
 * এখানে আমরা টুইটারের একটি মিনি ভার্সন ডিজাইন করব যেখানে ইউজাররা টুইট করতে পারবে, 
 * একে অপরকে ফলো/আনফলো করতে পারবে এবং নিউজ ফিড (News Feed) দেখতে পারবে।
 * 
 * এনক্যাপসুলেটেড ডেটা (Private State):
 * ১. `unordered_map<int, set<int>> followers`: কে কাকে ফলো করছে তার ট্র্যাকিং।
 * ২. `vector<pair<int, int>> tweets`: সিস্টেমে হওয়া সমস্ত টুইটের তালিকা {userId, tweetId}। 
 *    (যেহেতু vector এ পুশ করা হচ্ছে, তাই শেষের দিকের টুইটগুলো সবচেয়ে নতুন বা Recent হবে)।
 * 
 * বাইরের কেউ সরাসরি ফলোয়ার লিস্ট বা গ্লোবাল টুইট ভেক্টর চেঞ্জ করতে পারবে না। 
 * ইউজার শুধু `postTweet()`, `follow()`, `unfollow()` এবং `getNewsFeed()` মেথডগুলো কল করবে।
 */
