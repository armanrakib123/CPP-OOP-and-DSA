#include <iostream>
#include <vector>
#include <string>
#include <algorithm> // for std::swap
#include <cstdlib>   // for rand()

using namespace std;

// ১. Abstract Interface (ইউজার ইন্টারফেসের জন্য)
class IMusicPlayer {
public:
    virtual void addSong(string songName) = 0;
    virtual void play() = 0;
    virtual void next() = 0;
    virtual void prev() = 0;
    virtual void shuffle() = 0;
    virtual ~IMusicPlayer() {}
};

// ২. Concrete Implementation (Backend Engine)
class SpotifyEngine : public IMusicPlayer {
private:
    vector<string> playlist;
    int currentIndex;
    bool isPlaying;

    // হিডেন লজিক: Fisher-Yates Shuffle Algorithm (O(N) Time)
    void shufflePlaylist() {
        if (playlist.empty()) return;
        
        // বর্তমান প্লেলিস্ট এলোমেলো করা হচ্ছে
        for (int i = playlist.size() - 1; i > 0; i--) {
            int j = rand() % (i + 1);
            swap(playlist[i], playlist[j]);
        }
        cout << "[Engine] Playlist shuffled successfully using Fisher-Yates." << endl;
    }

public:
    SpotifyEngine() {
        currentIndex = 0;
        isPlaying = false;
        srand(time(NULL));
    }

    void addSong(string songName) override {
        playlist.push_back(songName);
        cout << "[System] Added song: " << songName << endl;
    }

    void play() override {
        if (playlist.empty()) {
            cout << "[Player] Playlist is empty!" << endl;
            return;
        }
        isPlaying = true;
        cout << "[Player] ▶ Playing: " << playlist[currentIndex] << endl;
    }

    void next() override {
        if (playlist.empty()) return;
        
        // Circular Logic: শেষের গানের পর Next চাপলে প্রথম গান বাজবে
        currentIndex = (currentIndex + 1) % playlist.size();
        cout << "[Player] ⏭ Skipped to Next." << endl;
        if (isPlaying) play();
    }

    void prev() override {
        if (playlist.empty()) return;
        
        // Circular Logic: প্রথম গানের আগে Prev চাপলে শেষের গান বাজবে
        currentIndex = (currentIndex - 1 + playlist.size()) % playlist.size();
        cout << "[Player] ⏮ Skipped to Previous." << endl;
        if (isPlaying) play();
    }

    void shuffle() override {
        cout << "\n--- Shuffle Button Clicked ---" << endl;
        // ইউজারের কাছে শাফেল প্রসেসটি অ্যাবস্ট্রাক্ট করা আছে
        shufflePlaylist();
        
        // শাফেল করার পর ইনডেক্স ০ থেকে প্লে শুরু হবে
        currentIndex = 0;
        play();
    }
};

int main() {
    cout << "--- Abstract Music Player System ---" << endl;

    IMusicPlayer* player = new SpotifyEngine();

    // প্লেলিস্ট তৈরি করা হচ্ছে
    player->addSong("Shape of You - Ed Sheeran");
    player->addSong("Blinding Lights - The Weeknd");
    player->addSong("Rolling in the Deep - Adele");

    cout << "\n--- Normal Playback ---" << endl;
    player->play(); // Play song 0
    player->next(); // Play song 1
    player->prev(); // Play song 0

    // শাফেল মোড অন করা হলো
    player->shuffle(); 
    
    // শাফেল হওয়ার পর নেক্সট দিলে নতুন সিকোয়েন্স অনুযায়ী গান বাজবে
    player->next(); 

    delete player;
    return 0;
}


























/**
 * Topic: System Design - Abstract Music Player (Spotify Engine)
 * File: 27_Design_Music_Player.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * স্পটিফাই (Spotify) বা অ্যাপল মিউজিকের মতো অ্যাপে আমরা শুধু "Play", "Next" বা "Shuffle" 
 * বাটনে ক্লিক করি। কিন্তু ব্যাকএন্ডে একটি জটিল ডেটা স্ট্রাকচার (যেমন Doubly Linked List বা 
 * Queue) মেইনটেইন করে গানের সিকোয়েন্স ঠিক রাখা হয় এবং শাফেল (Shuffle) অ্যালগরিদম কাজ করে।
 * 
 * আর্কিটেকচার:
 * ১. Base Class `IMusicPlayer`: ইউজার ইন্টারফেস (UI) এর সাথে যুক্ত মেথডগুলো।
 * ২. Derived Class `SpotifyEngine`: একটি `vector` এবং কারেন্ট `index` ব্যবহার করে 
 *    গান প্লে করা এবং Fisher-Yates অ্যালগরিদম ব্যবহার করে লিস্ট শাফেল করার লজিক হাইড করে রাখে।
 */
