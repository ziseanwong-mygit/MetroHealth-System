#ifndef DEMOGRAPHICS_HPP
#define DEMOGRAPHICS_HPP

#include "SinglyLinkedList.hpp"
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAX_CARE_TYPES = 10;

struct GroupStats {
    int count;
    double totalCost;
    double totalVisitDuration;
    string careTypeNames[MAX_CARE_TYPES];
    int careTypeCounts[MAX_CARE_TYPES];
    int numCareTypes;

    GroupStats()
        : count(0), totalCost(0.0), totalVisitDuration(0.0), numCareTypes(0) {
        for (int i = 0; i < MAX_CARE_TYPES; i++) {
            careTypeNames[i] = "";
            careTypeCounts[i] = 0;
        }
    }

    void addCareType(const string& careType) {
        for (int i = 0; i < numCareTypes; i++) {
            if (careTypeNames[i] == careType) {
                careTypeCounts[i]++;
                return;
            }
        }

        if (numCareTypes < MAX_CARE_TYPES) {
            careTypeNames[numCareTypes] = careType;
            careTypeCounts[numCareTypes] = 1;
            numCareTypes++;
        }
    }

    string getTopCareType() const {
        if (numCareTypes == 0) return "N/A";

        int maxIndex = 0;
        for (int i = 1; i < numCareTypes; i++) {
            if (careTypeCounts[i] > careTypeCounts[maxIndex]) {
                maxIndex = i;
            }
        }

        return careTypeNames[maxIndex];
    }

    double getAverageCost() const {
        return count > 0 ? totalCost / count : 0.0;
    }

    double getAverageVisitDuration() const {
        return count > 0 ? totalVisitDuration / count : 0.0;
    }
};

inline void calculateGroupStats(
    const SinglyLinkedList& list,
    GroupStats groups[AGE_GROUP_COUNT]
) {
    for (Node* current = list.getHead();
         current != nullptr;
         current = current->next) {

        const Patient& patient = current->data;
        int groupIndex = static_cast<int>(patient.ageGroup);

        if (groupIndex < 0 || groupIndex >= AGE_GROUP_COUNT) {
            continue;
        }

        groups[groupIndex].count++;
        groups[groupIndex].totalCost += patient.totalCost;
        groups[groupIndex].totalVisitDuration += patient.lengthOfStay;
        groups[groupIndex].addCareType(patient.careType);
    }
}

inline double calculateTotalBilling(const SinglyLinkedList& list) {
    double totalBilling = 0.0;

    for (Node* current = list.getHead();
         current != nullptr;
         current = current->next) {
        totalBilling += current->data.totalCost;
    }

    return totalBilling;
}

inline double calculateTotalVisitDuration(const SinglyLinkedList& list) {
    double totalDuration = 0.0;

    for (Node* current = list.getHead();
         current != nullptr;
         current = current->next) {
        totalDuration += current->data.lengthOfStay;
    }

    return totalDuration;
}

inline double calculateAverageVisitDuration(const SinglyLinkedList& list) {
    if (list.getSize() == 0) return 0.0;
    return calculateTotalVisitDuration(list) / list.getSize();
}

inline void printDemographicReport(
    const SinglyLinkedList& list,
    const string& facilityName
) {
    GroupStats groups[AGE_GROUP_COUNT];
    calculateGroupStats(list, groups);

    int totalPatients = list.getSize();
    double grandTotalCost = 0.0;

    for (int i = 0; i < AGE_GROUP_COUNT; i++) {
        grandTotalCost += groups[i].totalCost;
    }

    cout << "\n==============================================================================================================================\n";
    cout << "                      PATIENT DEMOGRAPHIC & BILLING CATEGORIZATION: " << facilityName << "\n";
    cout << "==============================================================================================================================\n";

    cout << left
         << setw(45) << "Age Group"
         << right
         << setw(10) << "Patients"
         << setw(10) << "% Total"
         << right
         << setw(24) << "  Preferred Care Type"
         << right
         << setw(18) << "Total Cost (MYR)"
         << setw(18) << "Avg Cost (MYR)"
         << "\n";

    cout << "------------------------------------------------------------------------------------------------------------------------------\n";

    for (int i = 0; i < AGE_GROUP_COUNT; i++) {
        int count = groups[i].count;
        double percentage =
            totalPatients > 0
                ? static_cast<double>(count) / totalPatients * 100.0
                : 0.0;

        cout << left
             << setw(45) << ageGroupLabel(static_cast<AgeGroup>(i))
             << right
             << setw(10) << count
             << fixed << setprecision(1)
             << setw(9) << percentage << "%"
             << "  "
             << right
             << setw(22) << groups[i].getTopCareType()
             << right
             << fixed << setprecision(2)
             << setw(18) << groups[i].totalCost
             << setw(18) << groups[i].getAverageCost()
             << "\n";
    }

    cout << "------------------------------------------------------------------------------------------------------------------------------\n";

    double overallAverage =
        totalPatients > 0 ? grandTotalCost / totalPatients : 0.0;

    cout << left
         << setw(45) << "TOTAL / OVERALL"
         << right
         << setw(10) << totalPatients
         << setw(10) << "100.0%"
         << left
         << setw(24) << "  -"
         << right
         << fixed << setprecision(2)
         << setw(18) << grandTotalCost
         << setw(18) << overallAverage
         << "\n";

    cout << "==============================================================================================================================\n";
}

// ============================================================
// Combined Demographic & Billing Report - All Facilities
// ============================================================

inline void printDemographicReportAll(
    const SinglyLinkedList& facilityA,
    const SinglyLinkedList& facilityB,
    const SinglyLinkedList& facilityC
) {
    // One shared statistics array for all three facilities
    GroupStats groups[AGE_GROUP_COUNT];

    // Accumulate Facility A
    calculateGroupStats(
        facilityA,
        groups
    );

    // Continue accumulating Facility B
    calculateGroupStats(
        facilityB,
        groups
    );

    // Continue accumulating Facility C
    calculateGroupStats(
        facilityC,
        groups
    );

    int totalPatients =
        facilityA.getSize() +
        facilityB.getSize() +
        facilityC.getSize();

    double grandTotalCost = 0.0;

    for (int i = 0; i < AGE_GROUP_COUNT; i++) {
        grandTotalCost += groups[i].totalCost;
    }

    cout << "\n==============================================================================================================================\n";
    cout << "                  PATIENT DEMOGRAPHIC & BILLING CATEGORIZATION: ALL FACILITIES\n";
    cout << "==============================================================================================================================\n";

    cout << left
         << setw(45) << "Age Group"
         << right
         << setw(10) << "Patients"
         << setw(10) << "% Total"
         << setw(24) << "Preferred Care Type"
         << setw(18) << "Total Cost (MYR)"
         << setw(18) << "Avg Cost (MYR)"
         << "\n";

    cout << "------------------------------------------------------------------------------------------------------------------------------\n";

    for (int i = 0; i < AGE_GROUP_COUNT; i++) {

        int count =
            groups[i].count;

        double percentage =
            totalPatients > 0
                ? static_cast<double>(count)
                    / totalPatients * 100.0
                : 0.0;

        cout << left
             << setw(45)
             << ageGroupLabel(
                    static_cast<AgeGroup>(i)
                )

             << right
             << setw(10)
             << count

             << fixed
             << setprecision(1)
             << setw(9)
             << percentage
             << "%"

             << right
             << setw(24)
             << groups[i].getTopCareType()

             << fixed
             << setprecision(2)
             << setw(18)
             << groups[i].totalCost

             << setw(18)
             << groups[i].getAverageCost()

             << "\n";
    }

    cout << "------------------------------------------------------------------------------------------------------------------------------\n";

    double overallAverage =
        totalPatients > 0
            ? grandTotalCost / totalPatients
            : 0.0;

    cout << left
         << setw(45)
         << "TOTAL / OVERALL"

         << right
         << setw(10)
         << totalPatients

         << setw(10)
         << "100.0%"

         << setw(24)
         << "-"

         << fixed
         << setprecision(2)
         << setw(18)
         << grandTotalCost

         << setw(18)
         << overallAverage

         << "\n";

    cout << "==============================================================================================================================\n";
}

inline void printCareTypeSummary(
    const SinglyLinkedList& list,
    const string& facilityName
) {
    string names[MAX_CARE_TYPES];
    int counts[MAX_CARE_TYPES] = {0};
    double costs[MAX_CARE_TYPES] = {0.0};
    double visitDurations[MAX_CARE_TYPES] = {0.0};
    int distinctTypes = 0;

    for (Node* current = list.getHead();
         current != nullptr;
         current = current->next) {

        const Patient& patient = current->data;
        int foundIndex = -1;

        for (int i = 0; i < distinctTypes; i++) {
            if (names[i] == patient.careType) {
                foundIndex = i;
                break;
            }
        }

        if (foundIndex != -1) {
            counts[foundIndex]++;
            costs[foundIndex] += patient.totalCost;
            visitDurations[foundIndex] += patient.lengthOfStay;
        } else if (distinctTypes < MAX_CARE_TYPES) {
            names[distinctTypes] = patient.careType;
            counts[distinctTypes] = 1;
            costs[distinctTypes] = patient.totalCost;
            visitDurations[distinctTypes] = patient.lengthOfStay;
            distinctTypes++;
        }
    }

    cout << "\n====================================================================================================\n";
    cout << "                     CARE TYPE EXPENDITURE SUMMARY: " << facilityName << "\n";
    cout << "====================================================================================================\n";

    cout << left
         << setw(24) << "Care Type"
         << right
         << setw(12) << "Patients"
         << setw(20) << "Total Cost (MYR)"
         << setw(18) << "Avg Cost (MYR)"
         << setw(18) << "Avg Stay (hrs)"
         << "\n";

    cout << "----------------------------------------------------------------------------------------------------\n";

    for (int i = 0; i < distinctTypes; i++) {
        double averageCost =
            counts[i] > 0 ? costs[i] / counts[i] : 0.0;

        double averageStay =
            counts[i] > 0 ? visitDurations[i] / counts[i] : 0.0;

        cout << left
             << setw(24) << names[i]
             << right
             << setw(12) << counts[i]
             << fixed << setprecision(2)
             << setw(20) << costs[i]
             << setw(18) << averageCost
             << setw(18) << averageStay
             << "\n";
    }

    cout << "====================================================================================================\n";
}

inline void printTotalBillingComparison(
    const SinglyLinkedList& facilityA,
    const SinglyLinkedList& facilityB,
    const SinglyLinkedList& facilityC
) {
    double totalA = calculateTotalBilling(facilityA);
    double totalB = calculateTotalBilling(facilityB);
    double totalC = calculateTotalBilling(facilityC);

    int totalPatients =
        facilityA.getSize() +
        facilityB.getSize() +
        facilityC.getSize();

    double grandTotalBilling =
        totalA + totalB + totalC;
    cout << "\n==========================================================================================\n";
    cout << "                           TOTAL MEDICAL BILLING BY DATASET\n";
    cout << "==========================================================================================\n";

    cout << left
         << setw(35) << "Dataset"
         << right
         << setw(23) << "Patients"
         << setw(25) << "Total Billing (MYR)"
         << "\n";

    cout << "------------------------------------------------------------------------------------------\n";

    cout << left
         << setw(35) << "Facility A - General Hospital"
         << right
         << setw(23) << facilityA.getSize()
         << fixed << setprecision(2)
         << setw(25) << totalA
         << "\n";

    cout << left
         << setw(35) << "Facility B - University Medical Center"
         << right
         << setw(20) << facilityB.getSize()
         << setw(25) << totalB
         << "\n";

    cout << left
         << setw(35) << "Facility C - Community Clinic"
         << right
         << setw(23) << facilityC.getSize()
         << setw(25) << totalC
         << "\n";

    cout << "------------------------------------------------------------------------------------------\n";

    cout << left
        << setw(35) << "TOTAL / ALL FACILITIES"
        << right
        << setw(23) << totalPatients
        << fixed << setprecision(2)
        << setw(25) << grandTotalBilling
        << "\n";

    cout << "==========================================================================================\n";
}

inline void printDatasetComparison(
    const SinglyLinkedList& facilityA,
    const SinglyLinkedList& facilityB,
    const SinglyLinkedList& facilityC
) {
    const SinglyLinkedList* facilities[3] = {
        &facilityA, &facilityB, &facilityC
    };

    string names[3] = {
        "Facility A", "Facility B", "Facility C"
    };

    cout << "\n================================================================================================================\n";
    cout << "                         DATASET EXPENDITURE & VISIT DURATION COMPARISON\n";
    cout << "================================================================================================================\n";

    cout << left
         << setw(20) << "Dataset"
         << right
         << setw(12) << "Patients"
         << setw(22) << "Total Billing"
         << setw(20) << "Avg Cost"
         << setw(20) << "Total Stay"
         << setw(18) << "Avg Stay"
         << "\n";

    cout << "----------------------------------------------------------------------------------------------------------------\n";

    for (int i = 0; i < 3; i++) {
        int patientCount = facilities[i]->getSize();
        double totalBilling = calculateTotalBilling(*facilities[i]);
        double totalStay = calculateTotalVisitDuration(*facilities[i]);

        double averageCost =
            patientCount > 0 ? totalBilling / patientCount : 0.0;

        double averageStay =
            patientCount > 0 ? totalStay / patientCount : 0.0;

        cout << left
             << setw(20) << names[i]
             << right
             << setw(12) << patientCount
             << fixed << setprecision(2)
             << setw(22) << totalBilling
             << setw(20) << averageCost
             << setw(20) << totalStay
             << setw(18) << averageStay
             << "\n";
    }

    cout << "================================================================================================================\n";
}

inline void printAgeGroupExpenditureComparison(
    const SinglyLinkedList& facilityA,
    const SinglyLinkedList& facilityB,
    const SinglyLinkedList& facilityC
) {
    GroupStats groupsA[AGE_GROUP_COUNT];
    GroupStats groupsB[AGE_GROUP_COUNT];
    GroupStats groupsC[AGE_GROUP_COUNT];

    calculateGroupStats(facilityA, groupsA);
    calculateGroupStats(facilityB, groupsB);
    calculateGroupStats(facilityC, groupsC);

    cout << "\n================================================================================================================\n";
    cout << "                              AGE GROUP EXPENDITURE COMPARISON\n";
    cout << "================================================================================================================\n";

    cout << left
         << setw(45) << "Age Group"
         << right
         << setw(22) << "Facility A (MYR)"
         << setw(22) << "Facility B (MYR)"
         << setw(22) << "Facility C (MYR)"
         << "\n";

    cout << "----------------------------------------------------------------------------------------------------------------\n";

    for (int i = 0; i < AGE_GROUP_COUNT; i++) {
        cout << left
             << setw(45) << ageGroupLabel(static_cast<AgeGroup>(i))
             << right
             << fixed << setprecision(2)
             << setw(22) << groupsA[i].totalCost
             << setw(22) << groupsB[i].totalCost
             << setw(22) << groupsC[i].totalCost
             << "\n";
    }

    cout << "================================================================================================================\n";
}

inline void printAgeGroupVisitDurationComparison(
    const SinglyLinkedList& facilityA,
    const SinglyLinkedList& facilityB,
    const SinglyLinkedList& facilityC
) {
    GroupStats groupsA[AGE_GROUP_COUNT];
    GroupStats groupsB[AGE_GROUP_COUNT];
    GroupStats groupsC[AGE_GROUP_COUNT];

    calculateGroupStats(facilityA, groupsA);
    calculateGroupStats(facilityB, groupsB);
    calculateGroupStats(facilityC, groupsC);

    cout << "\n================================================================================================================\n";
    cout << "                          AGE GROUP AVERAGE VISIT DURATION COMPARISON\n";
    cout << "================================================================================================================\n";

    cout << left
         << setw(45) << "Age Group"
         << right
         << setw(22) << "Facility A (hrs)"
         << setw(22) << "Facility B (hrs)"
         << setw(22) << "Facility C (hrs)"
         << "\n";

    cout << "----------------------------------------------------------------------------------------------------------------\n";

    for (int i = 0; i < AGE_GROUP_COUNT; i++) {
        cout << left
             << setw(45) << ageGroupLabel(static_cast<AgeGroup>(i))
             << right
             << fixed << setprecision(2)
             << setw(22) << groupsA[i].getAverageVisitDuration()
             << setw(22) << groupsB[i].getAverageVisitDuration()
             << setw(22) << groupsC[i].getAverageVisitDuration()
             << "\n";
    }

    cout << "================================================================================================================\n";
}

#endif
