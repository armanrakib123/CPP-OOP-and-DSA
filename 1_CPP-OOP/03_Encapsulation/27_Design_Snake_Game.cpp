#include <iostream>
#include <deque>
#include <vector>
#include <string>

using namespace std;

class SnakeGame {
private:
    int width;
    int height;
    int score;
    deque<pair<int, int>> snakeBody;
    vector<pair<int, int>> foodList;
    int foodIndex;

    // দেয়াল বা নিজের শরীরের সাথে সংঘর্ষ (Collision) চেক করার প্রাইভেট মেথড
    bool isCollision(int r, int c) {
        // ১. দেয়ালের সাথে ধাক্কা
        if (r < 0 || r >= height || c < 0 || c >= width) return true;
        
        // ২. নিজের শরীরের সাথে ধাক্কা (তবে লেজ বাদে, কারণ লেজ সরে যাবে)
        for (int i = 0; i < snakeBody.size() - 1; i++) {
            if (snakeBody[i].first == r && snakeBody[i].second == c) return true;
        }
        return false;
    }

public:
    SnakeGame(int w, int h, vector<pair<int, int>>& food) {
        width = w;
        height = h;
        foodList = food;
        foodIndex = 0;
        score = 0;
        
        // শুরুতে সাপ (0, 0) পজিশনে থাকবে
        snakeBody.push_front({0, 0});
    }

    // মুভমেন্ট মেথড (Returns current score, or -1 if game over)
    int move(string direction) {
        // বর্তমান মাথার পজিশন
        int r = snakeBody.front().first;
        int c = snakeBody.front().second;

        // নতুন মাথার পজিশন ক্যালকুলেট
        if (direction == "U") r--;
        else if (direction == "D") r++;
        else if (direction == "L") c--;
        else if (direction == "R") c++;

        // সংঘর্ষ চেক
        if (isCollision(r, c)) {
            cout << "[Game Over] Snake collided!" << endl;
            return -1;
        }

        // নতুন মাথা যোগ করা
        snakeBody.push_front({r, c});

        // ফুড চেক (যদি ফুড লিস্টে আরও খাবার থাকে এবং পজিশন মিলে যায়)
        if (foodIndex < foodList.size() && 
            r == foodList[foodIndex].first && c == foodList[foodIndex].second) {
            score++;
            foodIndex++;
            cout << "Food eaten! Score: " << score << endl;
            // খাবার খেলে লেজ কাটা যাবে না, তাই সাইজ বড় হলো
        } else {
            // খাবার না খেলে লেজ এক ঘর ছোট হয়ে যাবে (যাতে সাইজ ঠিক থাকে)
            snakeBody.pop_back();
        }

        return score;
    }
};

int main() {
    // ফুড লিস্ট: সাপটি (1,2) এবং (0,1) এ খাবার পাবে
    vector<pair<int, int>> food = {{1, 2}, {0, 1}};
    
    // 3x2 গ্রিডের গেম
    SnakeGame game(3, 2, food);

    cout << "--- Snake Game Started ---" << endl;
    
    cout << "Move R -> Score: " << game.move("R") << endl; // মাথা: (0, 1) -> Food Eaten!
    cout << "Move D -> Score: " << game.move("D") << endl; // মাথা: (1, 1)
    cout << "Move R -> Score: " << game.move("R") << endl; // মাথা: (1, 2) -> Food Eaten!
    
    // দেয়ালের বাইরে যাওয়ার চেষ্টা (Game Over)
    cout << "Move U -> Score: " << game.move("U") << endl; // মাথা: (0, 2) (গ্রিড সাইজ: র=2, কলাম=3)
    cout << "Move R -> Score: " << game.move("R") << endl; // মাথা: (0, 3) -> Wall Collision! (-1)

    return 0;
}






























/**
 * Topic: System Design - LeetCode 353 (Design Snake Game)
 * File: 27_Design_Snake_Game.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 353 (Design Snake Game) এর একটি সিম্প্লিফায়েড ডিজাইন।
 * এখানে আমরা ক্লাসিক স্নেক গেমের ব্যাকএন্ড বা লজিক ইঞ্জিন তৈরি করব।
 * 
 * এনক্যাপসুলেশন (Data Hiding):
 * ১. সাপের বডি `deque<pair<int, int>> snakeBody` এ স্টোর করা হবে (মাথা সামনে, লেজ পেছনে)।
 * ২. গেমের স্কোর, গ্রিডের সাইজ এবং ফুড লিস্ট সম্পূর্ণ প্রাইভেট থাকবে। 
 * ৩. বাইরে থেকে শুধু `move(direction)` ফাংশন কল করা হবে (যেমন U, D, L, R)।
 * ৪. ভেতরের লজিক নিজেই চেক করবে যে সাপটি দেয়ালের সাথে ধাক্কা খেয়েছে কিনা (Wall Collision) 
 *    বা নিজের শরীরের সাথে ধাক্কা খেয়েছে কিনা (Self Collision)।
 */
