#include <iostream>
#include <vector>

using namespace std;

// ১. Abstract Interface (অ্যাডমিন বা ইউজারের জন্য)
class ICourseScheduler {
public:
    virtual void addPrerequisite(int course, int preReq) = 0;
    virtual bool canFinishAllCourses() = 0;
    virtual ~ICourseScheduler() {}
};

// ২. Concrete Graph Engine Implementation
class GraphSchedulerEngine : public ICourseScheduler {
private:
    int numCourses;
    vector<vector<int>> adjList; // Directed Graph: PreReq -> Course

    // হিডেন গ্রাফ ট্রাভার্সাল লজিক (DFS for Cycle Detection)
    // states: 0 = unvisited, 1 = visiting (in current path), 2 = visited (completely safe)
    bool hasCycle(int node, vector<int>& state) {
        if (state[node] == 1) return true;  // একই পাথে আবার এই নোডটি পেয়েছি, মানে Cycle আছে!
        if (state[node] == 2) return false; // এই নোডটি আগে থেকেই সেফ প্রমাণিত

        state[node] = 1; // বর্তমান পাথে ভিজিট করা হচ্ছে

        for (int neighbor : adjList[node]) {
            if (hasCycle(neighbor, state)) {
                return true;
            }
        }

        state[node] = 2; // নোড এবং এর সব চাইল্ড সেফ
        return false;
    }

public:
    GraphSchedulerEngine(int n) : numCourses(n) {
        adjList.resize(n);
    }

    // O(1) Time
    void addPrerequisite(int course, int preReq) override {
        adjList[preReq].push_back(course);
        cout << "[System] Rule added: To take Course " << course << ", first complete Course " << preReq << "." << endl;
    }

    // O(V + E) Time Complexity (অ্যাবস্ট্রাক্ট করা হয়েছে)
    bool canFinishAllCourses() override {
        cout << "\n[Engine] Running Deep First Search (DFS) Cycle Detection..." << endl;
        
        vector<int> state(numCourses, 0);

        // গ্রাফের সব নোড চেক করা (কারণ গ্রাফটি ডিসকানেক্টেড হতে পারে)
        for (int i = 0; i < numCourses; i++) {
            if (state[i] == 0) {
                if (hasCycle(i, state)) {
                    return false; // সাইকেল পাওয়া গেছে, কোর্স শেষ করা যাবে না
                }
            }
        }
        return true; // কোনো সাইকেল নেই, সব কোর্স শেষ করা যাবে
    }
};

int main() {
    cout << "--- Abstract Course Scheduler System ---" << endl;

    // মোট ৩টি কোর্স আছে (0, 1, 2)
    ICourseScheduler* scheduler = new GraphSchedulerEngine(3);

    // রুল: ১ করতে ০ লাগবে, ২ করতে ১ লাগবে
    scheduler->addPrerequisite(1, 0);
    scheduler->addPrerequisite(2, 1);

    if (scheduler->canFinishAllCourses()) {
        cout << "[Result] Yes, it is possible to finish all courses." << endl;
    } else {
        cout << "[Result] No, a cycle was detected. Cannot finish courses." << endl;
    }

    // একটি ডেডলক বা সাইকেল তৈরি করা হলো: ০ করতে ২ লাগবে! (0 -> 1 -> 2 -> 0)
    cout << "\n--- Adding a problematic rule ---" << endl;
    scheduler->addPrerequisite(0, 2);

    if (scheduler->canFinishAllCourses()) {
        cout << "[Result] Yes, it is possible to finish all courses." << endl;
    } else {
        cout << "[Result] No, a cycle was detected. Cannot finish courses. Deadlock!" << endl;
    }

    delete scheduler;
    return 0;
}


























/**
 * Topic: System Design - Course Scheduler System (Graph Abstraction)
 * File: 28_Design_Course_Scheduler.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 207 (Course Schedule) প্রবলেমের একটি অবজেক্ট ওরিয়েন্টেড ডিজাইন। 
 * ভার্সিটিতে কিছু কোর্স নেওয়ার আগে প্রি-রিকুইজিট (Prerequisite) কোর্স নিতে হয়। 
 * যদি কোনো সার্কেল বা সাইকেল (Cycle) তৈরি হয় (যেমন A নিতে B লাগবে, আবার B নিতে A লাগবে), 
 * তবে কোর্সগুলো শেষ করা সম্ভব নয়। এই সাইকেল ডিটেকশনের জন্য গ্রাফ থিওরি (Topological Sort / DFS) 
 * ব্যবহার করতে হয়। 
 * 
 * অ্যাবস্ট্রাকশন:
 * ইউজারের কাছে শুধু `addPrerequisite()` এবং `canFinishAllCourses()` মেথডগুলো ওপেন থাকবে। 
 * গ্রাফ তৈরি করা এবং সাইকেল ডিটেক্ট করার জটিল লজিকটি (DFS algorithm) ক্লাসের ভেতরে লুকায়িত থাকবে।
 */