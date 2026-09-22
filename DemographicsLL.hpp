#ifndef DEMOGRAPHICS_LL_HPP
#define DEMOGRAPHICS_LL_HPP

#include "SinglyLinkedList.hpp"
#include "Demographics.hpp" 
#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

inline void printDemographicReportLL(const SinglyLinkedList& list, const string& facilityName) {
    GroupStats groups[AGE_GROUP_COUNT];

    for (Node* curr = list.getHead(); curr != nullptr; curr = curr->next) {
        const Patient& p = curr->data;
        int g = (int)p.ageGroup;
        groups[g].count++;
        groups[g].totalCost += p.totalCost;
        groups[g].addCareType(p.careType);
    }

    int totalPatients = list.getSize();
    double grandTotalCost = 0.0;
    for (int i = 0; i < AGE_GROUP_COUNT; i++) {
        grandTotalCost += groups[i].totalCost;
    }

    cout << "\n==================================================================================================\n";
    cout << "          DEMOGRAPHIC CATEGORIZATION REPORT (LINKED LIST): " << facilityName << "\n";
    cout << "==================================================================================================\n";
    cout << left << setw(32) << "Age Group Category"
        << right << setw(10) << "Patients"
        << setw(10) << "% Total"
        << left << setw(20) << "  Top Care Type"
        << right << setw(16) << "Total Cost(MYR)"
        << setw(16) << "Avg Cost(MYR)" << "\n";
    cout << "--------------------------------------------------------------------------------------------------\n";

    for (int i = 0; i < AGE_GROUP_COUNT; i++) {
        AgeGroup ag = (AgeGroup)i;
        int count = groups[i].count;
        double pct = (totalPatients > 0) ? ((double)count / totalPatients * 100.0) : 0.0;
        double total = groups[i].totalCost;
        double avg = (count > 0) ? (total / count) : 0.0;

        cout << left << setw(32) << ageGroupLabel(ag)
            << right << setw(10) << count
            << fixed << setprecision(1) << setw(9) << pct << "%"
            << "  " << left << setw(18) << groups[i].getTopCareType()
            << right << fixed << setprecision(2) << setw(16) << total
            << setw(16) << avg << "\n";
    }
    cout << "==================================================================================================\n";
}

inline void printCareTypeSummaryLL(const SinglyLinkedList& list, const string& facilityName) {
    string names[MAX_CARE_TYPES];
    int counts[MAX_CARE_TYPES] = { 0 };
    double costs[MAX_CARE_TYPES] = { 0.0 };
    int distinctTypes = 0;

    for (Node* curr = list.getHead(); curr != nullptr; curr = curr->next) {
        const Patient& p = curr->data;
        int found = -1;
        for (int j = 0; j < distinctTypes; j++) {
            if (names[j] == p.careType) {
                found = j;
                break;
            }
        }
        if (found != -1) {
            counts[found]++;
            costs[found] += p.totalCost;
        }
        else if (distinctTypes < MAX_CARE_TYPES) {
            names[distinctTypes] = p.careType;
            counts[distinctTypes] = 1;
            costs[distinctTypes] = p.totalCost;
            distinctTypes++;
        }
    }

    cout << "\n------------------------------------------------------------------------------------------\n";
    cout << "               CARE TYPE BREAKDOWN (LINKED LIST): " << facilityName << "\n";
    cout << "------------------------------------------------------------------------------------------\n";
    cout << left << setw(22) << "Care Type"
        << right << setw(12) << "Patients"
        << setw(18) << "Total Cost(MYR)"
        << setw(18) << "Avg Cost(MYR)" << "\n";
    cout << "------------------------------------------------------------------------------------------\n";

    for (int i = 0; i < distinctTypes; i++) {
        double avg = (counts[i] > 0) ? (costs[i] / counts[i]) : 0.0;
        cout << left << setw(22) << names[i]
            << right << setw(12) << counts[i]
            << fixed << setprecision(2) << setw(18) << costs[i]
            << setw(18) << avg << "\n";
    }
}

#endif