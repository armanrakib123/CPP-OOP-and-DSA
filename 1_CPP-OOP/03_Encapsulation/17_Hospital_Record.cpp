#include <iostream>
#include <string>

using namespace std;

class PatientRecord {
private:
    string patientId;
    string name;
    string bloodGroup;
    string diagnosis; // Highly sensitive data

public:
    PatientRecord(string pId, string pName, string bg) {
        patientId = pId;
        name = pName;
        bloodGroup = bg;
        diagnosis = "Not Diagnosed Yet";
    }

    // --- GETTERS ---
    string getName() const { return name; }
    string getBloodGroup() const { return bloodGroup; }
    
    // রোগীর রোগ নির্ণয়ের তথ্য দেখার জন্য (এটিও লগ করা যেতে পারে, তবে সিম্পল রাখছি)
    string getDiagnosis() const { return diagnosis; }

    // --- SECURE MUTATOR (RBAC) ---
    // ডায়াগনোসিস আপডেট করার জন্য বৈধ ডক্টরের আইডি লাগবে
    void updateDiagnosis(string doctorId, string newDiagnosis) {
        // রিয়েল সিস্টেমে ডেটাবেস থেকে ডক্টর আইডি চেক করা হয়। আমরা এখানে ডেমো লজিক দিচ্ছি:
        // আইডি "DOC-" দিয়ে শুরু হলে বৈধ ধরছি।
        if (doctorId.substr(0, 4) == "DOC-") {
            diagnosis = newDiagnosis;
            cout << "[Success] Diagnosis updated securely by Doctor ID: " << doctorId << endl;
        } else {
            cout << "[SECURITY ALERT] Unauthorized attempt to update diagnosis! Invalid Doctor ID." << endl;
        }
    }
};

int main() {
    cout << "--- Hospital Patient Registry ---" << endl;
    PatientRecord patient("PAT-9988", "John Wick", "O-");

    cout << "Patient: " << patient.getName() << " | Blood Group: " << patient.getBloodGroup() << endl;
    cout << "Initial Diagnosis: " << patient.getDiagnosis() << endl;

    // ১. হ্যাকার বা নার্স (যাদের অথোরাইজেশন নেই) আপডেট করার চেষ্টা করছে
    cout << "\nAttempting update by unauthorized personnel (ID: STAFF-101)..." << endl;
    patient.updateDiagnosis("STAFF-101", "Severe Flu");

    // ২. আসল ডাক্তার আপডেট করছেন
    cout << "\nAttempting update by authorized Doctor (ID: DOC-404)..." << endl;
    patient.updateDiagnosis("DOC-404", "Severe Flu with high fever");

    // ৩. ফাইনাল ডায়াগনোসিস চেক
    cout << "\nFinal Diagnosis: " << patient.getDiagnosis() << endl;

    return 0;
}


























/**
 * Topic: Hospital Record (Role-Based Access Control)
 * File: 17_Hospital_Record.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা একটি হসপিটাল রেকর্ড সিস্টেম ডিজাইন করব যেখানে Role-Based Access Control (RBAC) থাকবে।
 * 
 * রুলস:
 * ১. রোগীর `diagnosis` (রোগ নির্ণয়) অত্যন্ত সংবেদনশীল (Sensitive) ডেটা, তাই এটি প্রাইভেট থাকবে।
 * ২. সাধারণ কেউ এই ডেটা পরিবর্তন করতে পারবে না। 
 * ৩. `updateDiagnosis()` মেথড কল করার সময় অবশ্যই একটি বৈধ `doctorID` দিতে হবে। 
 *    লজিক্যালি ভেরিফাই করার পরই রোগ নির্ণয়ের তথ্যটি আপডেট করা সম্ভব হবে।
 */