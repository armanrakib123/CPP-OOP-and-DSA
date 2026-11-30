#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <string>

using namespace std;

// ১. Base Class: General Social Network Graph
class SocialNetwork {
protected:
    // User ID -> Set of Followee IDs (কার ফলোয়ার কে)
    unordered_map<int, unordered_set<int>> followingList;

public:
    void follow(int followerId, int followeeId) {
        if (followerId != followeeId) {
            followingList[followerId].insert(followeeId);
            cout << "User " << followerId << " followed User " << followeeId << endl;
        }
    }

    void unfollow(int followerId, int followeeId) {
        followingList[followerId].erase(followeeId);
        cout << "User " << followerId << " unfollowed User " << followeeId << endl;
    }

    bool isFollowing(int followerId, int followeeId) {
        return followingList[followerId].count(followeeId);
    }
};

// ২. Derived Class: MiniTwitter (SocialNetwork কে ইনহেরিট করছে)
class MiniTwitter : public SocialNetwork {
private:
    struct Tweet {
        int userId;
        int tweetId;
        string content;
    };

    // গ্লোবাল টুইট টাইমলাইন
    vector<Tweet> globalTweets;

public:
    // টুইট পোস্ট
    void postTweet(int userId, int tweetId, string content) {
        globalTweets.push_back({userId, tweetId, content});
        cout << "User " << userId << " tweeted: \"" << content << "\"" << endl;
    }

    // নিউজ ফিড জেনারেট করা (সর্বোচ্চ ১০টি সাম্প্রতিক টুইট)
    vector<string> getNewsFeed(int userId) {
        vector<string> feed;
        int count = 0;

        // টাইমলাইন শেষের দিক থেকে রিড করা (নতুন টুইট আগে)
        for (int i = globalTweets.size() - 1; i >= 0 && count < 10; i--) {
            int author = globalTweets[i].userId;
            
            // যদি নিজের টুইট হয় অথবা যাকে ফলো করা হয় তার টুইট হয়
            // লক্ষ্য করুন: `isFollowing` ফাংশনটি আমাদের Base Class থেকে এসেছে
            if (author == userId || isFollowing(userId, author)) {
                feed.push_back(globalTweets[i].content);
                count++;
            }
        }
        return feed;
    }
};

int main() {
    MiniTwitter twitter;

    cout << "--- Mini Twitter Operations ---" << endl;

    // ১. টুইট পোস্ট
    twitter.postTweet(1, 101, "Learning C++ OOP!");
    twitter.postTweet(2, 102, "Design patterns are awesome.");

    // ২. ফলোয়ার রিলেশনশিপ তৈরি (Base Class methods)
    twitter.follow(1, 2);

    // ৩. ফিড রিড করা
    cout << "\nGenerating News Feed for User 1:" << endl;
    vector<string> feed = twitter.getNewsFeed(1);
    for (string tweet : feed) {
        cout << "  - " << tweet << endl;
    }

    // ৪. আনফলো করা এবং আবার ফিড চেক করা
    cout << endl;
    twitter.unfollow(1, 2);
    
    cout << "\nGenerating News Feed for User 1 after unfollowing User 2:" << endl;
    feed = twitter.getNewsFeed(1);
    for (string tweet : feed) {
        cout << "  - " << tweet << endl;
    }

    return 0;
}





























/**
 * Topic: System Design - Mini Twitter (Using Inheritance)
 * File: 24_Design_Mini_Twitter.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা ইনহেরিটেন্স ব্যবহার করে একটি 'SocialNetwork' বেস ক্লাস থেকে 'MiniTwitter' 
 * সাব-ক্লাস তৈরি করব।
 * 
 * ইনহেরিটেন্স ডিজাইন:
 * ১. Base Class `SocialNetwork`: সামাজিক যোগাযোগ মাধ্যমের সাধারণ বৈশিষ্ট্য ধারণ করে, যেমন- 
 *    ফলোয়ার সম্পর্ক ম্যাপ করা (`follow`, `unfollow` এবং সম্পর্ক ভেরিফিকেশন)।
 * ২. Derived Class `MiniTwitter : public SocialNetwork`: বেস ক্লাস থেকে ফলো মেকানিজম ইনহেরিট করে 
 *    টুইটার স্পেসিফিক মেথড যোগ করে, যেমন- টুইট পোস্ট করা (`postTweet`) এবং ফিড তৈরি করা (`getNewsFeed`)।
 *    এটি কোড রিইউজ করার একটি আদর্শ উদাহরণ।
 */
