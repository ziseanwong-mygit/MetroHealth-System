#ifndef DEMOGRAPHICS_HPP
#define DEMOGRAPHICS_HPP

#include "DynamicArray.hpp"
#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

const int MAX_CARE_TYPES = 10;

struct GroupStats {
	int count;
	double totalCost;
	string careTypeNames[MAX_CARE_TYPES];
	int careTypeCounts[MAX_CARE_TYPES];
	int numCareTypes;

	GroupStats() : count(0), totalCost(0.0), numCareTypes(0) {
		for (int i = 0; i < MAX_CARE_TYPES; ++i) {
			careTypeNames[i] = "";
			careTypeCounts[i] = 0;
		}
	}

	void addCareType(const string& ct) {
		for (int i = 0; i < numCareTypes; ++i) {
			if (careTypeNames[i] == ct) {
				careTypeCounts[i]++;
				return;
			}
		}
		if (numCareTypes < MAX_CARE_TYPES) {
			careTypeNames[numCareTypes] = ct;
			careTypeCounts[numCareTypes] = 1;
			numCareTypes++;
		}
	}

	string getTopCareType() const {
		if (numCareTypes == 0) return "N/A";
		int maxIdx = 0;
		for (int i = 1; i < numCareTypes; ++i) {
			if (careTypeCounts[i] > careTypeCounts[maxIdx]) {
				maxIdx = i;
			}
		}
		return careTypeNames[maxIdx];
	}
};

inline void printDemographicReport(const DynamicArray& arr, const string& facilityName) {
    GroupStats groups[AGE_GROUP_COUNT];

    for (int i = 0; i < arr.getSize(); i++) {
        const Patient& p = arr[i];
        int g = (int)p.ageGroup;
        groups[g].count++;
        groups[g].totalCost += p.totalCost;
        groups[g].addCareType(p.careType);
    }

    int totalPatients = arr.getSize();
    double grandTotalCost = 0.0;
    for (int i = 0; i < AGE_GROUP_COUNT; i++) {
        grandTotalCost += groups[i].totalCost;
    }

    cout << "\n========================================================================================\n";
    cout << "               DEMOGRAPHIC CATEGORIZATION REPORT: " << facilityName << "\n";
    cout << "========================================================================================\n";
    cout << left << setw(32) << "Age Group Category"
        << right << setw(10) << "Patients"
        << setw(10) << "% Total"
        << left << setw(20) << "  Top Care Type"
        << right << setw(16) << "Total Cost(MYR)"
        << setw(16) << "Avg Cost(MYR)" << "\n";
    cout << "----------------------------------------------------------------------------------------\n";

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

    cout << "----------------------------------------------------------------------------------------\n";
    double overallAvg = (totalPatients > 0) ? (grandTotalCost / totalPatients) : 0.0;
    cout << left << setw(32) << "TOTAL / OVERALL"
        << right << setw(10) << totalPatients
        << setw(10) << "100.0%"
        << "  " << left << setw(18) << "-"
        << right << fixed << setprecision(2) << setw(16) << grandTotalCost
        << setw(16) << overallAvg << "\n";
    cout << "========================================================================================\n";
}

inline void printCareTypeSummary(const DynamicArray& arr, const string& facilityName) {
    string names[MAX_CARE_TYPES];
    int counts[MAX_CARE_TYPES] = { 0 };
    double costs[MAX_CARE_TYPES] = { 0.0 };
    int distinctTypes = 0;

    for (int i = 0; i < arr.getSize(); i++) {
        const Patient& p = arr[i];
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

    cout << "\n--------------------------------------------------------------------------------\n";
    cout << "                    CARE TYPE BREAKDOWN: " << facilityName << "\n";
    cout << "--------------------------------------------------------------------------------\n";
    cout << left << setw(22) << "Care Type"
        << right << setw(12) << "Patients"
        << setw(18) << "Total Cost(MYR)"
        << setw(18) << "Avg Cost(MYR)" << "\n";
    cout << "--------------------------------------------------------------------------------\n";

    for (int i = 0; i < distinctTypes; i++) {
        double avg = (counts[i] > 0) ? (costs[i] / counts[i]) : 0.0;
        cout << left << setw(22) << names[i]
            << right << setw(12) << counts[i]
            << fixed << setprecision(2) << setw(18) << costs[i]
            << setw(18) << avg << "\n";
    }
    cout << "--------------------------------------------------------------------------------\n";
}

#endif