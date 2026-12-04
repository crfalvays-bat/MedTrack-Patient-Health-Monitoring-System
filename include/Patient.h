#ifndef PATIENT_H
#define PATIENT_H

#include <string>
#include "VitalRecord.h"
#include "EmergencyContact.h"

class Patient {
private:
    const int patientID;
    std::string fullName;
    int age;
    VitalRecord vitals;
    EmergencyContact contact;

public:
    Patient();
    Patient(int id, std::string name, int age);

    void setFullName(std::string name);
    void setAge(int age);
    void setVitals(const VitalRecord& vr);
    void setEmergencyContact(const EmergencyContact& ec);

    int getPatientID() const;
    std::string getFullName() const;
    int getAge() const;
    VitalRecord& getVitals();
    const VitalRecord& getVitals() const;
    const EmergencyContact& getEmergencyContact() const;

    void displayPatientRecord() const;
    void displayHealthSummary() const;
};

#endif
