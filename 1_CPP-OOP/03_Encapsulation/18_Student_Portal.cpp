#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

class StudentPortal {
private:
    string studentId;
    string name;
    double totalGradePoints;
    int creditsEarned;
    bool isGraduated;

public:
    StudentPortal(string id, string studentName) {
        studentId = id;
        name = studentName;
        totalGradePoints = 0.0;
        creditsEarned = 0;
        isGraduated = false;
    }

    // --- GETTERS ---
    string getName() const { return name; }
    int getCredits() const { return creditsEarned; }
    
    // Computed Getter: GPA সরাসরি স্টোর না করে ক্যালকুলেট করে দেখানো হচ্ছে
    double getGPA() const {
        if (creditsEarned == 0) return 0.0;
        return totalGradePoints / creditsEarned;
    }

    bool getGraduationStatus() const { return isGraduated; }

    // --- SECURE BUSINESS LOGIC ---
    // কোর্স রেজাল্ট যোগ করার মেথড (বিশ্ববিদ্যালয়ের অ্যাডমিন বা সিস্টেম কল করবে)
    void addCourseResult(int creditHours, double gradePoint) {
        if (creditHours <= 0 || gradePoint < 0.0 || gradePoint > 4.0) {
            cout << "[Error] Invalid course result data!" << endl;
            return;
        }

        // ফর্মুলা: Total Grade Points = sum of (Course Credit * Course Grade)
        totalGradePoints += (creditHours * gradePoint);
        creditsEarned += creditHours;
        
        cout << "[System] Course result added. Total Credits: " << creditsEarned << endl;
        
        // রেজাল্ট অ্যাড করার সাথে সাথেই গ্র্যাজুয়েশন স্ট্যাটাস রি-চেক করা
        checkGraduation();
    }

private:
    // প্রাইভেট হেল্পার: এটি শুধু ক্লাসের ভেতর থেকেই কল হবে
    void checkGraduation() {
        if (creditsEarned >= 120 && !isGraduated) {
            isGraduated = true;
            cout << "*** CONGRATULATIONS! " << name << " has fulfilled graduation requirements! ***" << endl;
        }
    }
};

int main() {
    StudentPortal student("STD-240", "Alice Smith");

    cout << "Student: " << student.getName() << " | Initial GPA: " << student.getGPA() << endl;

    // ১. ছাত্রটি সরাসরি তার GPA চেঞ্জ করার চেষ্টা করলে পারবে না কারণ কোনো setter নেই!
    // student.gpa = 4.0; // Error! 

    // ২. সিস্টেম রেজাল্ট আপডেট করছে
    cout << "\nAdding Semester 1 Results (15 credits, 3.8 average)..." << endl;
    student.addCourseResult(15, 3.8);

    cout << "Adding Semester 2 Results (15 credits, 4.0 average)..." << endl;
    student.addCourseResult(15, 4.0);

    // বর্তমান GPA দেখাচ্ছে
    cout << "\nCurrent GPA: " << fixed << setprecision(2) << student.getGPA() << endl;
    cout << "Graduated? : " << (student.getGraduationStatus() ? "Yes" : "No") << endl;

    // ৩. সরাসরি গ্র্যাজুয়েশনের জন্য আরও ৯০ ক্রেডিট অ্যাড করা হলো
    cout << "\nAdding remaining 90 credits (3.5 average)..." << endl;
    student.addCourseResult(90, 3.5);

    // ৪. ফাইনাল স্ট্যাটাস
    cout << "\nFinal GPA: " << fixed << setprecision(2) << student.getGPA() << endl;
    cout << "Graduated? : " << (student.getGraduationStatus() ? "Yes" : "No") << endl;

    return 0;
}





























/**
 * Topic: Student Portal Encapsulation (Computed Properties)
 * File: 18_Student_Portal.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা একটি স্টুডেন্ট পোর্টাল ডিজাইন করব যেখানে এনক্যাপসুলেশনের মাধ্যমে ডেটা ম্যানিপুলেশন ঠেকানো হয়।
 * 
 * রুলস:
 * ১. `gpa` এবং `creditsEarned` সম্পূর্ণ প্রাইভেট থাকবে। কোনো ছাত্র চাইলে সরাসরি তার GPA 4.0 করে দিতে পারবে না!
 * ২. `addCourseResult(credit, gradePoint)` মেথডের মাধ্যমে সেমিস্টারের রেজাল্ট ইনপুট দেওয়া হবে। 
 *    এই মেথডটি ভেতরে ভেতরে আগের GPA ও ক্রেডিটের সাথে বর্তমান ডেটা ক্যালকুলেট করে নতুন GPA সেট করবে।
 * ৩. `checkGraduation()` মেথড চেক করবে যে ছাত্রটি নির্দিষ্ট পরিমাণ ক্রেডিট (যেমন- ১২০) সম্পন্ন করেছে কিনা।
 */