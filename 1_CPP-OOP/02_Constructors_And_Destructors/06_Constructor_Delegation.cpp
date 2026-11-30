#include <iostream>
#include <string>

using namespace std;

class ServerConfig {
public:
    string ip;
    int port;
    string protocol;

    // ১. মূল কনস্ট্রাক্টর (Target Constructor): সকল মান নিয়ে এটি কাজ করে।
    ServerConfig(string ipAddress, int portNumber, string proto) {
        ip = ipAddress;
        port = portNumber;
        protocol = proto;
        cout << "[Target Constructor] Config loaded for " << ip << ":" << port << " over " << protocol << endl;
    }

    // ২. ডেলিগেটেড কনস্ট্রাক্টর ১ (Delegating Constructor): 
    // যদি প্রোটোকল না দেওয়া হয়, তবে এটি মেইন কনস্ট্রাক্টরকে কল করে ডিফল্ট প্রোটোকল "HTTP" সেট করবে।
    ServerConfig(string ipAddress, int portNumber) : ServerConfig(ipAddress, portNumber, "HTTP") {
        cout << "[Delegating Constructor 1] Protocol omitted. Defaulted to HTTP." << endl;
    }

    // ৩. ডেলিগেটেড কনস্ট্রাক্টর ২ (Delegating Constructor):
    // যদি আইপি ছাড়া শুধু পোর্ট নম্বর দেওয়া হয়, তবে এটি ১ম ডেলিগেটেড কনস্ট্রাক্টরকে কল করবে (যা পরবর্তীতে মূল কনস্ট্রাক্টরকে কল করবে)।
    ServerConfig(int portNumber) : ServerConfig("127.0.0.1", portNumber) {
        cout << "[Delegating Constructor 2] IP omitted. Defaulted to localhost (127.0.0.1)." << endl;
    }

    void display() {
        cout << "Server Address: " << protocol << "://" << ip << ":" << port << endl;
        cout << "--------------------------------------------------------" << endl;
    }
};

int main() {
    // ১. মেইন কনস্ট্রাক্টর কল (সব প্যারামিটার দিয়ে)
    cout << "Loading fullConfig:" << endl;
    ServerConfig fullConfig("192.168.1.1", 8080, "HTTPS");
    fullConfig.display();

    // ২. ১ম ডেলিগেটেড কনস্ট্রাক্টর কল (প্রোটোকল ছাড়া)
    cout << "Loading httpConfig:" << endl;
    ServerConfig httpConfig("8.8.8.8", 80);
    httpConfig.display();

    // ৩. ২য় ডেলিগেটেড কনস্ট্রাক্টর কল (আইপি ও প্রোটোকল ছাড়া)
    cout << "Loading localConfig:" << endl;
    ServerConfig localConfig(3000);
    localConfig.display();

    return 0;
}

































/**
 * Topic: Constructor Delegation (C++11)
 * File: 06_Constructor_Delegation.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * যখন একটি ক্লাসের এক বা একাধিক কনস্ট্রাক্টর তাদের কাজ সম্পন্ন করতে একই ক্লাসের অন্য আরেকটি কনস্ট্রাক্টরকে 
 * কল করে বা দায়িত্ব অর্পণ (delegate) করে, তখন তাকে Constructor Delegation বলা হয়। 
 * এটি কোড ডুপ্লিকেশন কমাতে (DRY - Don't Repeat Yourself প্রিন্সিপাল) চমৎকার ভূমিকা পালন করে।
 * 
 * রুলস:
 * ১. ডেলিগেশন কলটি অবশ্যই মেম্বার ইনিশিয়েলাইজেশন লিস্টে (Member Initialization List) হতে হবে, বডির ভেতরে নয়।
 *    যেমন: `ClassName() : ClassName(args) { ... }`
 * ২. একই সাথে অন্য কনস্ট্রাক্টরকে ডেলিগেট করা এবং অন্য ভ্যারিয়েবল ইনিশিয়েলাইজ করা সম্ভব নয় (Initialization list এ)।
 * ৩. Cyclical Delegation (বৃত্তাকার ডেলিগেশন) নিষিদ্ধ, যেখানে A কল করে B কে, আর B কল করে A কে। এটি ইনফিনিট লুপ তৈরি করবে।
 */