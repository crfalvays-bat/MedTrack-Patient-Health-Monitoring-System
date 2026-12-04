#include "../include/VitalRecord.h"
#include <iostream>
#include <iomanip>

VitalRecord::VitalRecord() : hasReadings(false) {
    for (int i = 0; i < 7; ++i) {
        heartRate[i] = 0;
    }
}

VitalRecord::VitalRecord(const int* rates, int size) : hasReadings(false) {
    for (int i = 0; i < 7; ++i) {
        heartRate[i] = 0;
    }
    setReadings(rates, size);
}

void VitalRecord::setReadings(const int* rates, int size) {
    if (rates == nullptr || size <= 0) {
        return;
    }
    int limit = (size < 7) ? size : 7;
    for (int i = 0; i < limit; ++i) {
        // Pointer notation used to read incoming array elements
        heartRate[i] = *(rates + i);
    }
    hasReadings = true;
}

void VitalRecord::updateReading(int idx, int val) {
    if (idx >= 0 && idx < 7) {
        heartRate[idx] = val;
        hasReadings = true;
    }
}

int VitalRecord::getReading(int idx) const {
    if (idx >= 0 && idx < 7) {
        return heartRate[idx];
    }
    return -1;
}

bool VitalRecord::hasData() const {
    return hasReadings;
}

int VitalRecord::searchReading(int target) const {
    if (!hasReadings) {
        return -1;
    }
    for (int i = 0; i < 7; ++i) {
        if (heartRate[i] == target) {
            return i;
        }
    }
    return -1;
}

int VitalRecord::getHighest() const {
    if (!hasReadings) {
        return -1;
    }
    int highest = heartRate[0];
    for (int i = 1; i < 7; ++i) {
        if (heartRate[i] > highest) {
            highest = heartRate[i];
        }
    }
    return highest;
}

int VitalRecord::getLowest() const {
    if (!hasReadings) {
        return -1;
    }
    int lowest = heartRate[0];
    for (int i = 1; i < 7; ++i) {
        if (heartRate[i] < lowest) {
            lowest = heartRate[i];
        }
    }
    return lowest;
}

double VitalRecord::calculateAverage(const int* data, int size) const {
    if (data == nullptr || size <= 0) {
        return 0.0;
    }
    int sum = 0;
    for (int i = 0; i < size; ++i) {
        // Required pointer notation array processing
        sum += *(data + i);
    }
    return static_cast<double>(sum) / size;
}

double VitalRecord::getAverage() const {
    if (!hasReadings) {
        return 0.0;
    }
    return calculateAverage(heartRate, 7);
}

int VitalRecord::countAboveAverage() const {
    if (!hasReadings) {
        return 0;
    }
    double avg = getAverage();
    int count = 0;
    for (int i = 0; i < 7; ++i) {
        if (heartRate[i] > avg) {
            ++count;
        }
    }
    return count;
}

void VitalRecord::displayReadings() const {
    if (!hasReadings) {
        std::cout << "No vital readings recorded yet.\n";
        return;
    }
    std::cout << "7-Day Heart Rate Readings (BPM):\n";
    for (int i = 0; i < 7; ++i) {
        std::cout << "  Day " << (i + 1) << ": " << heartRate[i] << " BPM\n";
    }
}
