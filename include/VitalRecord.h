#ifndef VITALRECORD_H
#define VITALRECORD_H

class VitalRecord {
private:
    int heartRate[7];
    bool hasReadings;

public:
    VitalRecord();
    VitalRecord(const int* rates, int size);

    void setReadings(const int* rates, int size);
    void updateReading(int idx, int val);

    int getReading(int idx) const;
    bool hasData() const;
    int searchReading(int target) const;
    int getHighest() const;
    int getLowest() const;
    double getAverage() const;
    double calculateAverage(const int* data, int size) const;
    int countAboveAverage() const;

    void displayReadings() const;
};

#endif
