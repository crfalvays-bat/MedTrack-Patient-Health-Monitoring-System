#include "../include/EmergencyContact.h"
#include <iostream>

EmergencyContact::EmergencyContact()
    : contactName("Not Provided"), relationship("Not Provided"), phoneNumber("Not Provided") {}

EmergencyContact::EmergencyContact(std::string name, std::string rel, std::string phone)
    : contactName(name), relationship(rel), phoneNumber(phone) {}

void EmergencyContact::setContactName(std::string name) {
    contactName = name;
}

void EmergencyContact::setRelationship(std::string rel) {
    relationship = rel;
}

void EmergencyContact::setPhoneNumber(std::string phone) {
    phoneNumber = phone;
}

std::string EmergencyContact::getContactName() const {
    return contactName;
}

std::string EmergencyContact::getRelationship() const {
    return relationship;
}

std::string EmergencyContact::getPhoneNumber() const {
    return phoneNumber;
}

void EmergencyContact::display() const {
    std::cout << "Emergency Contact : " << contactName << "\n"
              << "Relationship      : " << relationship << "\n"
              << "Phone Number      : " << phoneNumber << "\n";
}
