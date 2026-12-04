#include <iostream>
#include <string>
#include <limits>
#include <iomanip>
#include "../include/Patient.h"

void clearInputStream() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int getValidatedInt(const std::string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= minVal && value <= maxVal) {
            clearInputStream();
            return value;
        }
        std::cout << "Invalid input. Please enter a whole number between "
                  << minVal << " and " << maxVal << ".\n";
        clearInputStream();
    }
}

std::string getValidatedString(const std::string& prompt) {
    std::string input;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input);
        if (!input.empty()) {
            return input;
        }
        std::cout << "Input cannot be empty. Please try again.\n";
    }
}

void displayMenu() {
    std::cout << "\n====================================================\n"
              << "    MEDTRACK - PATIENT HEALTH MONITORING SYSTEM     \n"
              << "====================================================\n"
              << " 1. Enter Patient & Emergency Contact Information\n"
              << " 2. Enter 7 Daily Vital Readings (Heart Rate BPM)\n"
              << " 3. Display Complete Patient Record\n"
              << " 4. Search for a Vital Reading\n"
              << " 5. Display Highest Heart Rate\n"
              << " 6. Display Lowest Heart Rate\n"
              << " 7. Display Average Heart Rate\n"
              << " 8. Update a Vital Reading\n"
              << " 9. Display Emergency Contact\n"
              << "10. Display Complete Health Summary\n"
              << "11. Emerging Computing Connection (AI, Blockchain, Quantum)\n"
              << " 0. Exit\n"
              << "====================================================\n";
}

void displayEmergingComputingInfo() {
    std::cout << "\n====================================================\n"
              << "   EMERGING COMPUTING IN HEALTHCARE (MEDTRACK)      \n"
              << "====================================================\n"
              << "1. Artificial Intelligence (AI):\n"
              << "   Machine learning models analyze longitudinal heart rate\n"
              << "   trends to detect early arrhythmias, predict patient\n"
              << "   deterioration, and personalize clinical alerts.\n\n"
              << "2. Blockchain Technology:\n"
              << "   Decentralized, tamper-evident ledgers secure electronic\n"
              << "   health records (EHRs), ensuring patient consent and\n"
              << "   verifiable audit trails across hospitals.\n\n"
              << "3. Quantum Computing:\n"
              << "   Quantum algorithms accelerate molecular simulation for\n"
              << "   drug discovery and optimize complex diagnostic modeling\n"
              << "   beyond classical computational limits.\n"
              << "====================================================\n";
}

int main() {
    // Pointer to a dynamically allocated Patient object (satisfies pointer-to-object requirement)
    Patient* patientPtr = nullptr;
    int choice = -1;

    while (choice != 0) {
        displayMenu();
        choice = getValidatedInt("Select an option (0-11): ", 0, 11);

        switch (choice) {
            case 1: {
                int id = getValidatedInt("Enter Patient ID (1 - 999999): ", 1, 999999);
                std::string name = getValidatedString("Enter Patient Full Name: ");
                int age = getValidatedInt("Enter Patient Age (1 - 130): ", 1, 130);

                std::string cName = getValidatedString("Enter Emergency Contact Name: ");
                std::string rel = getValidatedString("Enter Relationship: ");
                std::string phone = getValidatedString("Enter Emergency Contact Phone Number: ");

                // Preserve existing vital readings if re-entering patient info
                VitalRecord existingVitals;
                bool hadExistingVitals = false;
                if (patientPtr != nullptr) {
                    if (patientPtr->getVitals().hasData()) {
                        existingVitals = patientPtr->getVitals();
                        hadExistingVitals = true;
                    }
                    delete patientPtr;
                }

                // Construct new Patient (initializes const patientID via member initializer list)
                patientPtr = new Patient(id, name, age);
                EmergencyContact ec(cName, rel, phone);
                patientPtr->setEmergencyContact(ec);
                if (hadExistingVitals) {
                    patientPtr->setVitals(existingVitals);
                }

                std::cout << "\nPatient and emergency contact information saved successfully.\n";
                break;
            }

            case 2: {
                if (patientPtr == nullptr) {
                    std::cout << "\nPlease enter patient information first (Option 1).\n";
                    break;
                }
                int rates[7];
                std::cout << "\nEnter 7 daily resting heart rate readings (30 - 250 BPM):\n";
                for (int i = 0; i < 7; ++i) {
                    rates[i] = getValidatedInt("  Day " + std::to_string(i + 1) + " BPM: ", 30, 250);
                }
                patientPtr->getVitals().setReadings(rates, 7);
                std::cout << "\nAll 7 daily vital readings recorded successfully.\n";
                break;
            }

            case 3: {
                if (patientPtr == nullptr) {
                    std::cout << "\nNo patient record found. Please select Option 1 first.\n";
                    break;
                }
                patientPtr->displayPatientRecord();
                break;
            }

            case 4: {
                if (patientPtr == nullptr || !patientPtr->getVitals().hasData()) {
                    std::cout << "\nNo vital readings available to search. Complete Options 1 and 2 first.\n";
                    break;
                }
                int target = getValidatedInt("Enter heart rate value (BPM) to search: ", 30, 250);
                int foundIdx = patientPtr->getVitals().searchReading(target);
                if (foundIdx != -1) {
                    std::cout << "Reading " << target << " BPM found on Day " << (foundIdx + 1)
                              << " (index " << foundIdx << ").\n";
                } else {
                    std::cout << "Reading " << target << " BPM was not found in the 7-day record.\n";
                }
                break;
            }

            case 5: {
                if (patientPtr == nullptr || !patientPtr->getVitals().hasData()) {
                    std::cout << "\nNo vital readings available. Complete Options 1 and 2 first.\n";
                    break;
                }
                std::cout << "Highest Heart Rate: " << patientPtr->getVitals().getHighest() << " BPM\n";
                break;
            }

            case 6: {
                if (patientPtr == nullptr || !patientPtr->getVitals().hasData()) {
                    std::cout << "\nNo vital readings available. Complete Options 1 and 2 first.\n";
                    break;
                }
                std::cout << "Lowest Heart Rate: " << patientPtr->getVitals().getLowest() << " BPM\n";
                break;
            }

            case 7: {
                if (patientPtr == nullptr || !patientPtr->getVitals().hasData()) {
                    std::cout << "\nNo vital readings available. Complete Options 1 and 2 first.\n";
                    break;
                }
                std::cout << std::fixed << std::setprecision(2)
                          << "Average Heart Rate: " << patientPtr->getVitals().getAverage() << " BPM\n";
                break;
            }

            case 8: {
                if (patientPtr == nullptr || !patientPtr->getVitals().hasData()) {
                    std::cout << "\nNo vital readings available to update. Complete Options 1 and 2 first.\n";
                    break;
                }
                int day = getValidatedInt("Enter day number to update (1 - 7): ", 1, 7);
                int newVal = getValidatedInt("Enter new heart rate reading (30 - 250 BPM): ", 30, 250);
                patientPtr->getVitals().updateReading(day - 1, newVal);
                std::cout << "Day " << day << " reading updated to " << newVal << " BPM.\n";
                break;
            }

            case 9: {
                if (patientPtr == nullptr) {
                    std::cout << "\nNo patient record found. Please select Option 1 first.\n";
                    break;
                }
                std::cout << "\n--- Emergency Contact Details ---\n";
                patientPtr->getEmergencyContact().display();
                break;
            }

            case 10: {
                if (patientPtr == nullptr) {
                    std::cout << "\nNo patient record found. Please select Option 1 first.\n";
                    break;
                }
                patientPtr->displayHealthSummary();
                break;
            }

            case 11: {
                displayEmergingComputingInfo();
                break;
            }

            case 0: {
                std::cout << "\nExiting MedTrack. Stay healthy!\n";
                break;
            }
        }
    }

    delete patientPtr;
    patientPtr = nullptr;
    return 0;
}
