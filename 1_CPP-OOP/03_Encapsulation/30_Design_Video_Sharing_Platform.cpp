#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;

class VideoSharingPlatform {
private:
    int videoCounter;
    
    // Video ID -> Video Content (String)
    unordered_map<int, string> videos;
    
    // Analytics Maps: Video ID -> Counts
    unordered_map<int, int> views;
    unordered_map<int, int> likes;
    unordered_map<int, int> dislikes;

public:
    VideoSharingPlatform() {
        videoCounter = 1;
    }

    // ১. ভিডিও আপলোড করা (ইউনিক আইডি রিটার্ন করে)
    int uploadVideo(string content) {
        int videoId = videoCounter++;
        videos[videoId] = content;
        views[videoId] = 0;
        likes[videoId] = 0;
        dislikes[videoId] = 0;
        
        cout << "[System] Video Uploaded Successfully! Video ID: " << videoId << endl;
        return videoId;
    }

    // ২. ভিডিও রিমুভ বা মুছে ফেলা
    void removeVideo(int videoId) {
        if (videos.count(videoId)) {
            videos.erase(videoId);
            views.erase(videoId);
            likes.erase(videoId);
            dislikes.erase(videoId);
            cout << "[System] Video " << videoId << " has been removed." << endl;
        } else {
            cout << "[Error] Video not found!" << endl;
        }
    }

    // ৩. ভিডিও দেখা (ভিউ কাউন্ট বাড়বে)
    string watchVideo(int videoId) {
        if (videos.count(videoId)) {
            views[videoId]++; // এনক্যাপসুলেটেড কাউন্টার আপডেট
            return videos[videoId];
        }
        return "Error 404: Video not found.";
    }

    // ৪. ভিডিও লাইক করা
    void likeVideo(int videoId) {
        if (videos.count(videoId)) {
            likes[videoId]++;
            cout << "You liked Video " << videoId << "!" << endl;
        }
    }

    // ৫. ভিডিও ডিসলাইক করা
    void dislikeVideo(int videoId) {
        if (videos.count(videoId)) {
            dislikes[videoId]++;
            cout << "You disliked Video " << videoId << "." << endl;
        }
    }

    // ৬. ভিডিওর স্ট্যাটিস্টিকস দেখা
    void showStats(int videoId) {
        if (videos.count(videoId)) {
            cout << "\n--- Video " << videoId << " Stats ---" << endl;
            cout << "Views   : " << views[videoId] << endl;
            cout << "Likes   : " << likes[videoId] << endl;
            cout << "Dislikes: " << dislikes[videoId] << endl;
            cout << "----------------------" << endl;
        }
    }
};

int main() {
    VideoSharingPlatform youtube;

    // ১. ভিডিও আপলোড
    int myVideo = youtube.uploadVideo("OOP Encapsulation Tutorial");

    // ২. ভিডিও ওয়াচ করা (ভিউ বাড়বে)
    cout << "\nWatching Video..." << endl;
    cout << "Content: " << youtube.watchVideo(myVideo) << endl;
    cout << "Content: " << youtube.watchVideo(myVideo) << endl; // ২ বার দেখা হলো

    // ৩. লাইক ও ডিসলাইক করা
    youtube.likeVideo(myVideo);
    youtube.likeVideo(myVideo);
    youtube.dislikeVideo(myVideo);

    // ৪. স্ট্যাটিস্টিকস দেখা
    youtube.showStats(myVideo);

    // ৫. হ্যাক করার কোনো উপায় নেই, কারণ ভিউ এবং লাইক ভ্যারিয়েবলগুলো প্রাইভেট!

    return 0;
}































/**
 * Topic: System Design - Video Sharing Platform (YouTube-like)
 * File: 30_Design_Video_Sharing_Platform.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি একটি ভিডিও শেয়ারিং প্ল্যাটফর্মের (যেমন ইউটিউব) সিম্প্লিফায়েড ব্যাকএন্ড ডিজাইন।
 * 
 * এনক্যাপসুলেটেড ডেটা (Data Hiding):
 * ১. ভিডিওর কন্টেন্ট, ভিউ সংখ্যা, লাইক এবং ডিসলাইক সংখ্যা—এসব ডেটা সম্পূর্ণ প্রাইভেট ম্যাপের ভেতরে রাখা হবে।
 * ২. যদি ভিউ বা লাইকের সংখ্যা পাবলিক ভ্যারিয়েবল হতো, তবে হ্যাকাররা বট দিয়ে সরাসরি `likes = 1000000;` 
 *    করে ফেলতে পারত।
 * ৩. এর বদলে, সিস্টেম শুধু `watchVideo()`, `likeVideo()` ইত্যাদি মেথড এক্সপোজ করবে, 
 *    যা ভেতরে ভেতরে কাউন্টারগুলো বাড়াবে। অর্থাৎ, লজিক্যালি ভিউ বা লাইক ছাড়া সংখ্যা বাড়ানো অসম্ভব!
 */