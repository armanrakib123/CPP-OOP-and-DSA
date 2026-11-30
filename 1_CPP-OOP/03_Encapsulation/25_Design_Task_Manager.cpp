#include <iostream>
#include <string>

using namespace std;

class Task {
private:
    string taskId;
    string title;
    string assignee;
    string status; // "To Do", "In Progress", "Done"

public:
    Task(string id, string taskTitle) {
        taskId = id;
        title = taskTitle;
        assignee = "Unassigned";
        status = "To Do"; // ডিফল্ট স্ট্যাটাস
    }

    // --- GETTERS ---
    string getStatus() const { return status; }
    string getAssignee() const { return assignee; }
    
    // --- SETTERS & BUSINESS LOGIC ---
    
    // টাস্ক অ্যাসাইন করা
    void assignTo(string developerName) {
        if (status == "Done") {
            cout << "[Error] Cannot reassign a completed task!" << endl;
        } else {
            assignee = developerName;
            cout << "Task '" << title << "' assigned to " << assignee << endl;
        }
    }

    // স্টেট মেশিন ট্রানজিশন ১: স্টার্ট টাস্ক
    void startTask() {
        if (assignee == "Unassigned") {
            cout << "[Error] Cannot start an unassigned task!" << endl;
            return;
        }

        if (status == "To Do") {
            status = "In Progress";
            cout << "[Success] Task moved to 'In Progress'" << endl;
        } else {
            cout << "[Error] Task is already " << status << endl;
        }
    }

    // স্টেট মেশিন ট্রানজিশন ২: কমপ্লিট টাস্ক
    void completeTask() {
        if (status == "In Progress") {
            status = "Done";
            cout << "[Success] Task moved to 'Done'. Great job, " << assignee << "!" << endl;
        } else if (status == "To Do") {
            cout << "[Error] Cannot skip 'In Progress'. Start the task first!" << endl;
        } else {
            cout << "[Info] Task is already completed." << endl;
        }
    }
};

int main() {
    cout << "--- Initializing Task ---" << endl;
    Task ticket("JIRA-101", "Design Database Schema");

    // ১. অ্যাসাইন না করেই শুরু করার চেষ্টা
    cout << "\nAttempting to start unassigned task..." << endl;
    ticket.startTask(); // Error

    // ২. অ্যাসাইন করা
    cout << "\nAssigning task..." << endl;
    ticket.assignTo("Alice");

    // ৩. সরাসরি কমপ্লিট করার চেষ্টা (In Progress স্কিপ করে)
    cout << "\nAttempting to complete immediately..." << endl;
    ticket.completeTask(); // Error

    // ৪. সঠিক ফ্লো (To Do -> In Progress -> Done)
    cout << "\nFollowing correct workflow..." << endl;
    ticket.startTask();
    ticket.completeTask();

    // ৫. কমপ্লিট হওয়ার পর আবার অ্যাসাইন করার চেষ্টা
    cout << "\nAttempting to reassign completed task..." << endl;
    ticket.assignTo("Bob"); // Error

    return 0;
}




























/**
 * Topic: System Design - Task Manager (Jira-style State Machine)
 * File: 25_Design_Task_Manager.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি একটি রিয়েল-ওয়ার্ল্ড টাস্ক ম্যানেজার (যেমন- Jira বা Trello) এর ডিজাইন।
 * 
 * রুলস ও এনক্যাপসুলেশন লজিক:
 * ১. টাস্কের `status` (To Do, In Progress, Done) সম্পূর্ণ প্রাইভেট থাকবে। 
 * ২. টাস্কের ফ্লো একটি স্ট্রিক্ট স্টেট মেশিনের (State Machine) মতো কাজ করবে। 
 *    - 'To Do' থেকে 'In Progress' এ যাওয়া যাবে।
 *    - 'In Progress' থেকে 'Done' এ যাওয়া যাবে।
 *    - কেউ সরাসরি 'To Do' থেকে 'Done' এ লাফ দিতে পারবে না। 
 * ৩. টাস্ক শুরু করার আগে অবশ্যই কাউকে অ্যাসাইন (Assign) করতে হবে, নাহলে এরর দেবে।
 * ৪. এসব লজিক ক্লাসের ভেতরে এনক্যাপসুলেট করা থাকবে।
 */