#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <algorithm>

using namespace std;

// ১. Abstract Interface (ক্লায়েন্টের জন্য)
class IFileSharingSystem {
public:
    virtual int join(vector<int> ownedChunks) = 0;
    virtual void leave(int userID) = 0;
    virtual vector<int> request(int userID, int chunkID) = 0;
    virtual ~IFileSharingSystem() {}
};

// ২. Concrete P2P Implementation
class P2PFileSharing : public IFileSharingSystem {
private:
    int chunks; // মোট চাঙ্কের সংখ্যা
    int nextId; // নতুন ইউজারের জন্য সিরিয়াল আইডি
    
    // যে আইডিগুলো লিভ করেছে তাদের পুনরায় ব্যবহার করার জন্য Min-Heap
    priority_queue<int, vector<int>, greater<int>> reusedIds;
    
    // UserID -> Set of ChunkIDs (কোন ইউজারের কাছে কী কী চাঙ্ক আছে)
    unordered_map<int, unordered_set<int>> userChunks;
    
    // ChunkID -> Set of UserIDs (কোন চাঙ্কটি কোন কোন ইউজারের কাছে আছে)
    unordered_map<int, unordered_set<int>> chunkOwners;

public:
    P2PFileSharing(int m) {
        chunks = m;
        nextId = 1; // আইডি ১ থেকে শুরু হয়
    }

    // ইউজার জয়েন করলে একটি আইডি পাবে (O(C log K) Time)
    int join(vector<int> ownedChunks) override {
        int id;
        // যদি রিইউজ করার মতো কোনো আইডি থাকে, তবে ছোটটি নেব
        if (!reusedIds.empty()) {
            id = reusedIds.top();
            reusedIds.pop();
        } else {
            // নাহলে নতুন আইডি তৈরি করব
            id = nextId++;
        }

        // ইউজারের কাছে থাকা চাঙ্কগুলো ডেটাবেজে রেজিস্টার করব
        for (int chunk : ownedChunks) {
            userChunks[id].insert(chunk);
            chunkOwners[chunk].insert(id);
        }

        cout << "[System] User " << id << " joined the network." << endl;
        return id;
    }

    // ইউজার লিভ করলে তার ডেটা মুছে যাবে (O(C) Time)
    void leave(int userID) override {
        // ইউজারের কাছে থাকা চাঙ্কগুলোর ওনারশিপ থেকে ইউজারকে রিমুভ করব
        for (int chunk : userChunks[userID]) {
            chunkOwners[chunk].erase(userID);
        }
        userChunks.erase(userID); // ইউজারের রেকর্ড মুছে ফেলব
        
        // আইডিটি আবার ব্যবহার করার জন্য মিন-হিপে রেখে দেব
        reusedIds.push(userID);
        cout << "[System] User " << userID << " left the network." << endl;
    }

    // চাঙ্ক রিকোয়েস্ট করা (O(U log U) Time)
    vector<int> request(int userID, int chunkID) override {
        vector<int> result;
        
        // যদি চাঙ্কটি কারও কাছে থাকে
        if (chunkOwners.count(chunkID) && !chunkOwners[chunkID].empty()) {
            // যাদের কাছে আছে তাদের আইডি ভেক্টরে নিয়ে সর্ট (Sort) করব
            for (int owner : chunkOwners[chunkID]) {
                result.push_back(owner);
            }
            sort(result.begin(), result.end());

            // যেহেতু এই ইউজার চাঙ্কটি রিসিভ করেছে, এখন সে নিজেও এর একজন ওনার (Owner)
            userChunks[userID].insert(chunkID);
            chunkOwners[chunkID].insert(userID);
        }
        
        cout << "[System] User " << userID << " requested Chunk " << chunkID << ". Providers found: " << result.size() << endl;
        return result;
    }
};

int main() {
    cout << "--- P2P File Sharing System (Abstraction) ---" << endl;

    // ক্লায়েন্ট শুধু ইন্টারফেসের সাথে কথা বলবে
    IFileSharingSystem* p2p = new P2PFileSharing(4); // ৪টি চাঙ্কের ফাইল

    int user1 = p2p->join({1, 2}); // User 1 জয়েন করল
    int user2 = p2p->join({2, 3}); // User 2 জয়েন করল
    
    // User 1 চাঙ্ক ৩ রিকোয়েস্ট করল (User 2 এর কাছে আছে)
    vector<int> providers = p2p->request(user1, 3);
    cout << "  -> Providers for Chunk 3: ";
    for(int p : providers) cout << p << " ";
    cout << endl;

    p2p->leave(user1); // User 1 লিভ করল, তাই তার আইডি 1 ফ্রি হয়ে গেল

    int user3 = p2p->join({}); // User 3 জয়েন করল (ফ্রি হওয়া আইডি 1 পাবে)
    
    delete p2p;
    return 0;
}

























/**
 * Topic: System Design - LeetCode 1500 (Design a File Sharing System) using Abstraction
 * File: 21_Design_File_Sharing_System.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 1500 প্রবলেম (Premium)। একটি P2P (Peer-to-Peer) ফাইল শেয়ারিং সিস্টেম ডিজাইন 
 * করতে হবে। সিস্টেমে ইউজাররা জয়েন করতে পারে, ফাইল চাঙ্ক (Chunk) রিকোয়েস্ট করতে পারে, এবং লিভ 
 * (Leave) করতে পারে। এই জটিল ডিস্ট্রিবিউটেড লজিকগুলো একটি অ্যাবস্ট্রাক্ট ইন্টারফেসের আড়ালে থাকবে।
 * 
 * আর্কিটেকচার:
 * ১. Base Class `IFileSharingSystem`: ক্লায়েন্ট শুধু এই ইন্টারফেসের `join()`, `leave()`, `request()` 
 *    মেথডগুলো ব্যবহার করবে।
 * ২. Derived Class `P2PFileSharing`: ভেতরে Min-Heap (ইউজার আইডি রিইউজ করার জন্য) এবং 
 *    Map-Set (কোন চাঙ্ক কোন ইউজারের কাছে আছে তা ট্র্যাক করার জন্য) ব্যবহার করে লজিক ইমপ্লিমেন্ট করবে।
 *//**
 * Topic: System Design - LeetCode 1500 (Design a File Sharing System) using Abstraction
 * File: 21_Design_File_Sharing_System.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 1500 প্রবলেম (Premium)। একটি P2P (Peer-to-Peer) ফাইল শেয়ারিং সিস্টেম ডিজাইন 
 * করতে হবে। সিস্টেমে ইউজাররা জয়েন করতে পারে, ফাইল চাঙ্ক (Chunk) রিকোয়েস্ট করতে পারে, এবং লিভ 
 * (Leave) করতে পারে। এই জটিল ডিস্ট্রিবিউটেড লজিকগুলো একটি অ্যাবস্ট্রাক্ট ইন্টারফেসের আড়ালে থাকবে।
 * 
 * আর্কিটেকচার:
 * ১. Base Class `IFileSharingSystem`: ক্লায়েন্ট শুধু এই ইন্টারফেসের `join()`, `leave()`, `request()` 
 *    মেথডগুলো ব্যবহার করবে।
 * ২. Derived Class `P2PFileSharing`: ভেতরে Min-Heap (ইউজার আইডি রিইউজ করার জন্য) এবং 
 *    Map-Set (কোন চাঙ্ক কোন ইউজারের কাছে আছে তা ট্র্যাক করার জন্য) ব্যবহার করে লজিক ইমপ্লিমেন্ট করবে।
 */