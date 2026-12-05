# MedTrack: Object-Oriented Patient Health Monitoring System in C++

**Author:** Yino Alva  
**Faculty Advisor:** Dr. Victor Govindaswamy  
**Institution:** Concordia University Chicago — Bioinformatics And Technology Laboratory (BAT Lab)  

---

## Overview
**MedTrack** is a modular, object-oriented command-line patient health monitoring system built in C++17 on Ubuntu Linux. Designed to track, validate, and analyze longitudinal patient vital signs alongside emergency contact records, the application uses pointer-based array traversal (`*(ptr + i)`) across a 7-day resting heart rate dataset to compute weekly statistics and evaluate clinical thresholds for bradycardia (`< 60 BPM`) and tachycardia (`> 100 BPM`).

---

## UML Class Architecture & Design Principles
* **Composition (`has-a` Relationship):** The `Patient` class encapsulates dedicated `VitalRecord` and `EmergencyContact` objects to model real-world clinical records cleanly.
* **Modular Header/Implementation Separation:** Organized into header files (`include/*.h` with `#ifndef` include guards) and implementation files (`src/*.cpp`).
* **Data Integrity & Memory Safety:** Enforces `const` member initializer lists for immutable Patient IDs, `const`-correct accessor methods, defensive `cin` input validation loops, and pointer arithmetic traversal across fixed-size 7-day vital arrays.

---

## Interactive CLI Menu

```text
==================================================
   MEDTRACK - PATIENT HEALTH MONITORING SYSTEM
==================================================
1. Enter Patient & Emergency Contact Information
2. Enter 7 Daily Vital Readings (Heart Rate BPM)
3. Display Complete Patient Record
4. Search for a Vital Reading
5. Display Highest Heart Rate
6. Display Lowest Heart Rate
7. Display Average Heart Rate
8. Update a Vital Reading
9. Display Emergency Contact
10. Display Complete Health Summary
11. Emerging Computing Connection (AI, Blockchain, Quantum)
0. Exit
==================================================
```

---

## Project Links & Presentation
* **YouTube Code & Demo Walkthrough:** [Watch the 5–8 Minute Presentation](https://youtu.be/Gm8VR8W6qoY)
* **LinkedIn Project Post:** [View LinkedIn Post](https://www.linkedin.com/feed/update/urn:li:activity:7534856087116791808/)
