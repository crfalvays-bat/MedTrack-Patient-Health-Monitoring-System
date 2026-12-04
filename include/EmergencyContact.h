#ifndef EMERGENCYCONTACT_H
#define EMERGENCYCONTACT_H

#include <string>

class EmergencyContact {
private:
    std::string contactName;
    std::string relationship;
    std::string phoneNumber;

public:
    EmergencyContact();
    EmergencyContact(std::string name, std::string rel, std::string phone);

    void setContactName(std::string name);
    void setRelationship(std::string rel);
    void setPhoneNumber(std::string phone);

    std::string getContactName() const;
    std::string getRelationship() const;
    std::string getPhoneNumber() const;

    void display() const;
};

#endif
