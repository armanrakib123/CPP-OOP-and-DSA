#include <iostream>
#include <string>

using namespace std;

class StudentManager {
public:
    string studentName;
    int studentId;
    double mathMarks;
    double scienceMarks;
    double englishMarks;

    double calculateAverage() {
        return (mathMarks + scienceMarks + englishMarks) / 3.0;
    }

    string getLetterGrade() {
        double avg = calculateAverage();
        if (avg >= 90) return "A+ (Excellent)";
        else if (avg >= 80) return "A (Very Good)";
        else if (avg >= 70) return "B (Good)";
        else if (avg >= 60) return "C (Pass)";
        else return "F (Fail)";
    }

    void printReportCard() {
        cout << "============ REPORT CARD ============" << endl;
        cout << "Student ID   : " << studentId << endl;
        cout << "Student Name : " << studentName << endl;
        cout << "-------------------------------------" << endl;
        cout << "Math Marks   : " << mathMarks << endl;
        cout << "Science Marks: " << scienceMarks << endl;
        cout << "English Marks: " << englishMarks << endl;
        cout << "-------------------------------------" << endl;
        cout << "Average Marks: " << calculateAverage() << endl;
        cout << "Final Grade  : " << getLetterGrade() << endl;
        cout << "=====================================" << endl;
    }
};

int main() {
    StudentManager student;
    
    student.studentName = "Arafat Rahman";
    student.studentId = 202401;
    student.mathMarks = 95.5;
    student.scienceMarks = 88.0;
    student.englishMarks = 91.5;

    student.printReportCard();

    return 0;
}
























/**
 * Topic: Student Class Management System
 * File: 03_Student_Class_Management.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলটিতে আমরা বাস্তবসম্মত (Real-world) একটি স্টুডেন্ট ম্যানেজমেন্ট সিস্টেম তৈরি করব।
 * এখানে আমরা ক্লাসের ভেতরে কীভাবে লজিক (যেমন- মার্কস অনুযায়ী গ্রেড হিসাব করা) লিখতে হয় তা শিখব।
 * 
 * শেখার বিষয়সমূহ:
 * ১. ক্লাসের মেথডের ভেতরে লজিক্যাল কন্ডিশন (if-else) ব্যবহার।
 * ২. একটি অবজেক্টের বিভিন্ন এট্রিবিউটের ওপর ভিত্তি করে অন্য এট্রিবিউটের মান নির্ধারণ করা।
 */