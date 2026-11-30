#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Codec {
public:
    // Encodes a list of strings to a single string.
    string encode(vector<string>& strs) {
        string encoded = "";
        for (string s : strs) {
            encoded += to_string(s.length()) + "#" + s;
        }
        return encoded;
    }

    // Decodes a single string to a list of strings.
    vector<string> decode(string s) {
        vector<string> decoded;
        int i = 0;
        while (i < s.length()) {
            int hashPos = s.find('#', i); // '#' এর পজিশন খুঁজছি
            int len = stoi(s.substr(i, hashPos - i)); // দৈর্ঘ্য বের করছি
            
            // স্ট্রিংটি তুলে নিচ্ছি
            decoded.push_back(s.substr(hashPos + 1, len));
            
            // পরবর্তী স্ট্রিংয়ের জন্য ইনডেক্স সরাচ্ছি
            i = hashPos + 1 + len;
        }
        return decoded;
    }
};

int main() {
    Codec codec;
    vector<string> strs = {"Hello", "World", "C++", "is", "awesome"};
    
    string encoded = codec.encode(strs);
    cout << "Encoded: " << encoded << endl;
    
    vector<string> decoded = codec.decode(encoded);
    cout << "Decoded: [ ";
    for (string s : decoded) cout << s << " ";
    cout << "]" << endl;
    
    return 0;
}




























/*
 * Problem: 271. Encode and Decode Strings (LeetCode Medium)
 * 
 * Approach & Intuition:
 * অনেকগুলো স্ট্রিংয়ের একটি অ্যারে দেওয়া আছে। 
 * এদেরকে এনকোড (encode) করে একটিমাত্র স্ট্রিং বানাতে হবে। 
 * আবার সেই স্ট্রিংটিকে ডিকোড (decode) করে মূল স্ট্রিংয়ের অ্যারেটি ফেরত আনতে হবে।
 * 
 * Optimal Approach (Length + Delimiter):
 * আমরা প্রতিটি স্ট্রিংয়ের দৈর্ঘ্যের সাথে একটি ডেলিমিটার (যেমন '#') যুক্ত করে তারপর স্ট্রিংটি লিখব।
 * উদাহরণ: ["Hello", "World"] এনকোড হলে হবে "5#Hello5#World"।
 * ডিকোড করার সময় আমরা সংখ্যাটি পড়ব, '#' খুঁজব, এবং ঠিক ততগুলো ক্যারেক্টার সাব-স্ট্রিং হিসেবে তুলে নেব।
 * 
 * Time Complexity: O(N) - N হলো মোট ক্যারেক্টারের সংখ্যা।
 * Space Complexity: O(1) - (আউটপুট অ্যারে বাদে)।
 */