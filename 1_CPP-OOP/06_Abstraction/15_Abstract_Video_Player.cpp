#include <iostream>
#include <string>

using namespace std;

// ১. Abstract Video Player Interface
class IVideoPlayer {
public:
    virtual void play(string videoName) = 0;
    virtual void pause() = 0;
    virtual void seek(int seconds) = 0;
    virtual ~IVideoPlayer() {}
};

// ২. Concrete Implementation for VLC (Desktop Client)
class VLCPlayer : public IVideoPlayer {
public:
    void play(string videoName) override {
        cout << "[VLC] Loading H.264 Codec..." << endl;
        cout << "[VLC] Hardware Acceleration Enabled. Playing: " << videoName << endl;
    }

    void pause() override {
        cout << "[VLC] Video Paused. Buffering stream in memory..." << endl;
    }

    void seek(int seconds) override {
        cout << "[VLC] Skipping to " << seconds << "s. Adjusting keyframes..." << endl;
    }
};

// ৩. Concrete Implementation for HTML5 (Web Browser Client)
class HTML5Player : public IVideoPlayer {
public:
    void play(string videoName) override {
        cout << "[HTML5] Initializing <video> tag in DOM..." << endl;
        cout << "[HTML5] Fetching WebM stream via HTTP. Playing: " << videoName << endl;
    }

    void pause() override {
        cout << "[HTML5] Video Paused. Updating UI state to 'paused'." << endl;
    }

    void seek(int seconds) override {
        cout << "[HTML5] Fetching video chunks for time: " << seconds << "s..." << endl;
    }
};

// ক্লায়েন্ট ফাংশন (UI Controller)
void handleUserActions(IVideoPlayer* player, string movieName) {
    cout << "\n--- User clicks Play ---" << endl;
    player->play(movieName);
    
    cout << "\n--- User clicks Seek (skip intro) ---" << endl;
    player->seek(120);

    cout << "\n--- User clicks Pause ---" << endl;
    player->pause();
}

int main() {
    cout << "--- Abstract Media Player System ---" << endl;

    // ডেস্কটপ অ্যাপ্লিকেশনের জন্য VLC ইঞ্জিন ব্যবহার
    cout << "\n[Running on Desktop App]" << endl;
    IVideoPlayer* desktopApp = new VLCPlayer();
    handleUserActions(desktopApp, "Inception_1080p.mkv");

    // ওয়েব অ্যাপ্লিকেশনের জন্য HTML5 ইঞ্জিন ব্যবহার
    cout << "\n[Running on Web Browser]" << endl;
    IVideoPlayer* webApp = new HTML5Player();
    handleUserActions(webApp, "Inception_720p.webm");

    delete desktopApp;
    delete webApp;

    return 0;
}



























/**
 * Topic: Abstract Video Player (Media Codec Abstraction)
 * File: 15_Abstract_Video_Player.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * যখন আমরা একটি ভিডিও চালাই, তখন আন্ডারলাইং ভিডিও প্লেয়ার ইঞ্জিন (যেমন VLC বা HTML5) 
 * ভিডিওর অডিও-ভিজ্যুয়াল সিগন্যাল ডিকোড করে স্ক্রিনে রেন্ডার করে। এই ডিকোডিং প্রসেসটি অত্যন্ত জটিল। 
 * অ্যাপ্লিকেশন লেভেলে আমরা শুধু Play, Pause বা Seek ব্যবহার করি। এটিই অ্যাবস্ট্রাকশনের সৌন্দর্য!
 * 
 * আর্কিটেকচার:
 * ১. Base Class `IVideoPlayer`: প্লে, পজ এবং সিক (Seek) করার সাধারণ ইন্টারফেস।
 * ২. Derived Classes (`VLCPlayer`, `HTML5Player`): এরা ইন্টারফেসটিকে ইনহেরিট করে 
 *    নিজস্ব ডিকোডার ও রেন্ডারিং ইঞ্জিন ব্যবহার করে।
 */