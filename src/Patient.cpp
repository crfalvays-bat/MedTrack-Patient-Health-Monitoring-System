#include "../include/Patient.h"
#include <iostream>
#include <iomanip>

Patient::Patient()
    : patientID(0), fullName("Unassigned"), age(0), vitals(), contact() {}

Patient::Patient(int id, std::string name, int age)
    : patientID(id), fullName(name), age(age), vitals(), contact() {}

void Patient::setFullName(std::string name) {
    fullName = name;
}

void Patient::setAge(int age) {
    if (age > 0 && age <= 130) {
        this->age = age;
    }
}

void Patient::setVitals(const VitalRecord& vr) {
    vitals = vr;
}

void Patient::setEmergencyContact(const EmergencyContact& ec) {
    contact = ec;
}

int Patient::getPatientID() const {
    return patientID;
}

std::string Patient::getFullName() const {
    return fullName;
}

int Patient::getAge() const {
    return age;
}

VitalRecord& Patient::getVitals() {
    return vitals;
}

const VitalRecord& Patient::getVitals() const {
    return vitals;
}

const EmergencyContact& Patient::getEmergencyContact() const {
    return contact;
}

void Patient::displayPatientRecord() const {
    std::cout << "\n========================================\n"
              << "         COMPLETE PATIENT RECORD        \n"
              << "========================================\n"
              << "Patient ID        : " << patientID << "\n"
              << "Full Name         : " << fullName << "\n"
              << "Age               : " << age << "\n"
              << "----------------------------------------\n";
    contact.display();
    std::cout << "----------------------------------------\n";
    vitals.displayReadings();
    std::cout << "========================================\n";
}

void Patient::displayHealthSummary() const {
    std::cout << "\n========================================\n"
              << "         COMPLETE HEALTH SUMMARY        \n"
              << "========================================\n"
              << "Patient           : " << fullName << " (ID: " << patientID << ", Age: " << age << ")\n"
              << "----------------------------------------\n";

    if (!vitals.hasData()) {
        std::cout << "No heart rate readings recorded yet. Please select Option 2 first.\n"
                  << "========================================\n";
        return;
    }

    vitals.displayReadings();
    double avg = vitals.getAverage();
    int highest = vitals.getHighest();
    int lowest = vitals.getLowest();
    int aboveAvg = vitals.countAboveAverage();

    std::cout << "----------------------------------------\n"
              << std::fixed << std::setprecision(2)
              << "Average Heart Rate: " << avg << " BPM\n"
              << "Highest Heart Rate: " << highest << " BPM\n"
              << "Lowest Heart Rate : " << lowest << " BPM\n"
              << "Days Above Average: " << aboveAvg << " of 7 days\n"
              << "Health Status     : ";

    if (avg < 60.0) {
        std::cout << "Below Normal Resting Range (Bradycardia Alert)\n";
    } else if (avg <= 100.0) {
        std::cout << "Normal Resting Heart Rate Range (60-100 BPM)\n";
    } else {
        std::cout << "Elevated Resting Heart Rate Range (Tachycardia Alert)\n";
    }
    std::cout << "========================================\n";
}
