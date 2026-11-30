#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <unordered_map>

using namespace std;


class Solution {
public:
    vector<vector<string>> findDuplicate(vector<string>& paths) {
        unordered_map<string, vector<string>> contentMap;
        
        for (string pathInfo : paths) {
            stringstream ss(pathInfo);
            string dir;
            string fileInfo;
            
            // প্রথম শব্দটি হলো ডিরেক্টরি
            getline(ss, dir, ' ');
            
            // বাকি শব্দগুলো হলো ফাইল
            while (getline(ss, fileInfo, ' ')) {
                // filename(content) থেকে filename এবং content আলাদা করা
                int openBrace = fileInfo.find('(');
                int closeBrace = fileInfo.find(')');
                
                string filename = fileInfo.substr(0, openBrace);
                string content = fileInfo.substr(openBrace + 1, closeBrace - openBrace - 1);
                
                string fullPath = dir + "/" + filename;
                
                // ম্যাপে কন্টেন্ট অনুযায়ী পাথ সেভ করা
                contentMap[content].push_back(fullPath);
            }
        }
        
        vector<vector<string>> result;
        for (auto& entry : contentMap) {
            // যদি ডুপ্লিকেট থাকে (সাইজ > 1)
            if (entry.second.size() > 1) {
                result.push_back(entry.second);
            }
        }
        
        return result;
    }
};

int main() {
    vector<string> paths = {
        "root/a 1.txt(abcd) 2.txt(efgh)",
        "root/c 3.txt(abcd)",
        "root/c/d 4.txt(efgh)",
        "root 4.txt(efgh)"
    };
    
    Solution sol;
    vector<vector<string>> res = sol.findDuplicate(paths);
    
    cout << "Duplicate Files Grouped:\n";
    for (auto& group : res) {
        cout << "[ ";
        for (string p : group) cout << p << " ";
        cout << "]\n";
    }
    // Output groups for "abcd" and "efgh"
    
    return 0;
}
























/*
 * Problem: 609. Find Duplicate File in System (LeetCode Medium) - **FAANG System Parsing**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু ডিরেক্টরি এবং ফাইলের তথ্য একটি স্ট্রিং অ্যারেতে দেওয়া আছে। 
 * ফরম্যাট: "root/d1/d2 file1.txt(content1) file2.txt(content2) ..."
 * আপনাকে এমন ফাইলগুলোর পাথ (path) বের করতে হবে যাদের "কন্টেন্ট" (content) হুবহু একই (Duplicate)।
 * 
 * Optimal Approach (Hash Map for Content Grouping):
 * এটি Group Anagrams এর মতো একটি গ্রুপিং প্রবলেম।
 * ১. একটি Hash Map `contentMap` নেব, যার:
 *    - Key হবে ফাইলের কন্টেন্ট (যেমন: "content1")।
 *    - Value হবে একটি লিস্ট (vector of strings) যেখানে ওই কন্টেন্টের সবগুলো ফাইলের ফুল পাথ (full path) থাকবে।
 * ২. প্রতিটি স্ট্রিংকে (path info) পার্স (parse) করব:
 *    - প্রথম অংশটি হলো ডিরেক্টরি পাথ।
 *    - পরের অংশগুলো হলো ফাইলনেম এবং কন্টেন্ট: `filename(content)`।
 *    - কন্টেন্টকে আলাদা (extract) করে Key হিসেবে ব্যবহার করব।
 *    - ফাইলের ফুল পাথ: `directory + "/" + filename` বানিয়ে ম্যাপে সেভ করব।
 * ৩. শেষে ম্যাপের যে এন্ট্রিগুলোর লিস্টের সাইজ 1 এর চেয়ে বড় (অর্থাৎ ডুপ্লিকেট আছে), সেগুলো রেজাল্টে রাখব।
 * 
 * Time Complexity: O(N * L) - যেখানে N হলো ফাইলের সংখ্যা এবং L হলো স্ট্রিংয়ের গড় দৈর্ঘ্য।
 * Space Complexity: O(N * L) - ম্যাপ এবং রেজাল্টের জন্য।
 */