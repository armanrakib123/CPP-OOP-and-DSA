#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>

using namespace std;


class Solution {
private:
    unordered_map<string, unordered_map<string, double>> adj;
    
    double dfs(string curr, string target, unordered_set<string>& visited, double currentProduct) {
        // যদি টার্গেটে পৌঁছে যাই
        if (curr == target) return currentProduct;
        
        visited.insert(curr);
        
        // নেইবারগুলোতে যাওয়া
        for (auto& neighbor : adj[curr]) {
            string nextNode = neighbor.first;
            double weight = neighbor.second;
            
            if (visited.find(nextNode) == visited.end()) {
                double result = dfs(nextNode, target, visited, currentProduct * weight);
                // যদি ভ্যালিড পাথ পাওয়া যায়
                if (result != -1.0) {
                    return result;
                }
            }
        }
        
        return -1.0;
    }

public:
    vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values, vector<vector<string>>& queries) {
        // ১. গ্রাফ তৈরি করা
        for (int i = 0; i < equations.size(); i++) {
            string u = equations[i][0];
            string v = equations[i][1];
            double val = values[i];
            
            adj[u][v] = val;
            adj[v][u] = 1.0 / val;
        }
        
        vector<double> results;
        
        // ২. কুয়েরিগুলো প্রসেস করা
        for (auto& q : queries) {
            string src = q[0];
            string dst = q[1];
            
            // যদি কোনো একটি নোড গ্রাফে না থাকে
            if (adj.find(src) == adj.end() || adj.find(dst) == adj.end()) {
                results.push_back(-1.0);
            } else {
                unordered_set<string> visited;
                results.push_back(dfs(src, dst, visited, 1.0));
            }
        }
        
        return results;
    }
};

int main() {
    vector<vector<string>> equations = {{"a", "b"}, {"b", "c"}};
    vector<double> values = {2.0, 3.0};
    vector<vector<string>> queries = {{"a", "c"}, {"b", "a"}, {"a", "e"}, {"a", "a"}, {"x", "x"}};
    
    Solution sol;
    vector<double> res = sol.calcEquation(equations, values, queries);
    
    cout << "Query Results: ";
    for (double r : res) cout << r << " ";
    cout << endl;
    // Output: 6 0.5 -1 1 -1 
    
    return 0;
}

























/*
 * Problem: 399. Evaluate Division (LeetCode Medium) - **FAANG Graph Core**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু সমীকরণ (equations) দেওয়া আছে, যেমন A / B = 2.0, B / C = 3.0।
 * আমাদের কিছু কুয়েরি (queries) দেওয়া হবে, যেমন A / C এর মান কত?
 * যদি A / B = 2.0 এবং B / C = 3.0 হয়, তবে A / C = (A / B) * (B / C) = 2.0 * 3.0 = 6.0।
 * 
 * Optimal Approach (Graph + DFS):
 * এই সমস্যাটিকে একটি Directed Graph হিসেবে চিন্তা করা যায়।
 * - নোড: ভ্যারিয়েবলগুলো (A, B, C...)
 * - এজ (Edge): A থেকে B তে একটি ডিরেক্টেড এজ থাকবে যার ওয়েট (weight) হবে 2.0।
 * - উল্টো এজ: B থেকে A তে একটি এজ থাকবে যার ওয়েট হবে 1 / 2.0 = 0.5।
 * 
 * প্রতিটি কুয়েরির (A / C) জন্য আমরা A থেকে C পর্যন্ত DFS চালাব এবং পথে পাওয়া ওয়েটগুলো গুণ করব।
 * যদি A বা C গ্রাফে না থাকে, বা A থেকে C তে পৌঁছানো সম্ভব না হয়, তবে -1.0 রিটার্ন করব।
 * 
 * Time Complexity: O(Q * (V + E)) - যেখানে Q কুয়েরি সংখ্যা।
 * Space Complexity: O(V + E)
 */