#include <iostream>
#include <stack>

using namespace std;


class StockSpanner {
private:
    // Pair: {price, span}
    stack<pair<int, int>> st;

public:
    StockSpanner() {
        // Constructor
    }
    
    int next(int price) {
        int span = 1; // বর্তমান দিনের জন্য 1
        
        // আগের দিনগুলোর দাম যদি ছোট বা সমান হয়, তবে তাদের span যোগ করা
        while (!st.empty() && st.top().first <= price) {
            span += st.top().second;
            st.pop();
        }
        
        // বর্তমান দাম এবং তার মোট span পুশ করা
        st.push({price, span});
        
        return span;
    }
};

// টেস্টিং ফাংশন
int main() {
    StockSpanner* spanner = new StockSpanner();
    cout << spanner->next(100) << " "; // Output: 1
    cout << spanner->next(80) << " ";  // Output: 1
    cout << spanner->next(60) << " ";  // Output: 1
    cout << spanner->next(70) << " ";  // Output: 2 (70, 60)
    cout << spanner->next(60) << " ";  // Output: 1
    cout << spanner->next(75) << " ";  // Output: 4 (75, 60, 70, 60)
    cout << spanner->next(85) << endl; // Output: 6 (85, 75, 60, 70, 60, 80)
    
    delete spanner;
    return 0;
}




















/*
 * Problem: 901. Online Stock Span (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি স্টকের প্রতিদিনের দাম আসবে। বর্তমান দিনের "Stock Span" হলো বর্তমান দিনের দামের চেয়ে 
 * সমান বা কম দাম টানা কতদিন ছিল (বর্তমান দিনসহ) তার সংখ্যা।
 * 
 * Optimal Approach (Monotonic Decreasing Stack):
 * আমরা একটি স্ট্যাক ব্যবহার করব যা `pair<price, span>` সেভ করে রাখবে।
 * যখন নতুন একটি দাম আসবে, আমরা স্ট্যাকের টপ চেক করব। 
 * যদি টপের দাম বর্তমান দামের চেয়ে ছোট বা সমান হয়, তার মানে আগের সেই দিনগুলোর Span বর্তমান দিনের সাথে যোগ হবে।
 * আমরা টপগুলো পপ করব এবং তাদের Span গুলো যোগ করে বর্তমান Span বের করব এবং স্ট্যাকে পুশ করব।
 * এটি Next Greater Element এর ঠিক উল্টো কনসেপ্ট।
 * 
 * Time Complexity: O(1) Amortized (প্রতিটি দাম একবার পুশ এবং একবার পপ হয়)।
 * Space Complexity: O(n)
 */