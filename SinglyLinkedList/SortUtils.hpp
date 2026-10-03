#ifndef SORT_UTILS_HPP
#define SORT_UTILS_HPP

#include "Patient.hpp"
#include "SinglyLinkedList.hpp"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

enum SortCriterion {
    SORT_BY_AGE,
    SORT_BY_VISIT_DURATION,
    SORT_BY_TOTAL_COST
};

enum SortOrder {
    ASCENDING,
    DESCENDING
};

struct SortPerformanceMetrics {
    string algorithmName;
    string datasetName;
    string criterionName;
    string orderName;
    int recordCount;
    long long comparisons;
    long long swaps;
    double exeTimeMicroseconds;
    double exeTimeMilliseconds;
    size_t memoryFootprintBytes;
    size_t pointerOverheadBytes;
    string timeComplexityBest;
    string timeComplexityAvg;
    string timeComplexityWorst;
    string spaceComplexity;
    string accessComplexity;

    SortPerformanceMetrics()
        : recordCount(0), comparisons(0), swaps(0), exeTimeMicroseconds(0.0),
          exeTimeMilliseconds(0.0), memoryFootprintBytes(0), pointerOverheadBytes(0),
          timeComplexityBest("N/A"), timeComplexityAvg("N/A"),
          timeComplexityWorst("N/A"), spaceComplexity("N/A"), accessComplexity("N/A") {}
};

inline string formatDouble(double value, int precision = 2) {
    ostringstream output;
    output << fixed << setprecision(precision) << value;
    return output.str();
}

inline string getCriterionLabel(SortCriterion criterion) {
    switch (criterion) {
        case SORT_BY_AGE: return "Age";
        case SORT_BY_VISIT_DURATION: return "Visit Duration (Length of Stay)";
        case SORT_BY_TOTAL_COST: return "Total Medical Cost";
        default: return "Unknown";
    }
}

inline string getOrderLabel(SortOrder order) {
    return order == ASCENDING ? "Ascending" : "Descending";
}

inline bool shouldSwapPatients(const Patient& first, const Patient& second, SortCriterion criterion, SortOrder order = ASCENDING) {
    if (criterion == SORT_BY_AGE)
        return order == ASCENDING ? first.age > second.age : first.age < second.age;
    if (criterion == SORT_BY_VISIT_DURATION)
        return order == ASCENDING ? first.lengthOfStay > second.lengthOfStay : first.lengthOfStay < second.lengthOfStay;
    if (criterion == SORT_BY_TOTAL_COST)
        return order == ASCENDING ? first.totalCost > second.totalCost : first.totalCost < second.totalCost;
    return false;
}

inline double getPatientKey(const Patient& patient, SortCriterion criterion) {
    switch (criterion) {
        case SORT_BY_AGE: return static_cast<double>(patient.age);
        case SORT_BY_VISIT_DURATION: return static_cast<double>(patient.lengthOfStay);
        case SORT_BY_TOTAL_COST: return patient.totalCost;
        default: return 0.0;
    }
}

inline bool comesBefore(const Patient& first, const Patient& second, SortCriterion criterion, SortOrder order) {
    double firstKey = getPatientKey(first, criterion);
    double secondKey = getPatientKey(second, criterion);
    return order == ASCENDING ? firstKey < secondKey : firstKey > secondKey;
}

inline void displaySortedPatients(const SinglyLinkedList& list, const string& title, int limit = 15) {
    cout << "\n==============================================================================================================\n";
    cout << "            SORTED PATIENT LIST (SINGLY LINKED LIST - First " << limit << " records): " << title << "\n";
    cout << "==============================================================================================================\n";
    cout << left << setw(12) << "Patient ID"
         << right << setw(6) << "Age"
         << left << setw(20) << "  Care Type"
         << right << setw(10) << "Stay(hrs)"
         << setw(14) << "Rate(MYR)"
         << setw(10) << "Visits"
         << setw(16) << "Total Cost(MYR)" << "\n";
    cout << "--------------------------------------------------------------------------------------------------------------\n";

    int count = 0;
    for (Node* current = list.getHead(); current != nullptr && count < limit; current = current->next) {
        const Patient& patient = current->data;
        cout << left << setw(12) << patient.patientID
             << right << setw(6) << patient.age
             << "  " << left << setw(18) << patient.careType
             << right << setw(10) << patient.lengthOfStay
             << fixed << setprecision(2) << setw(14) << patient.baseCostPerHour
             << setw(10) << patient.visitsPerYear
             << setw(16) << patient.totalCost << "\n";
        count++;
    }
    cout << "--------------------------------------------------------------------------------------------------------------\n";
    cout << "Total records: " << list.getSize() << "\n";
}

inline void displaySortingPerformance(const SortPerformanceMetrics& metrics) {
    cout << "\n==============================================================================================================\n";
    cout << "                                        SORTING PERFORMANCE SUMMARY\n";
    cout << "==============================================================================================================\n";
    cout << left << setw(28) << "Algorithm" << ": " << metrics.algorithmName << "\n";
    cout << left << setw(28) << "Dataset" << ": " << metrics.datasetName << "\n";
    cout << left << setw(28) << "Sort Criterion" << ": " << metrics.criterionName << "\n";
    cout << left << setw(28) << "Order" << ": " << metrics.orderName << "\n";
    cout << left << setw(28) << "Records" << ": " << metrics.recordCount << "\n";
    cout << left << setw(28) << "Comparisons" << ": " << metrics.comparisons << "\n";
    cout << left << setw(28) << "Swaps / Movements" << ": " << metrics.swaps << "\n";
    cout << left << setw(28) << "Execution Time (us)" << ": " << fixed << setprecision(2) << metrics.exeTimeMicroseconds << "\n";
    cout << left << setw(28) << "Execution Time (ms)" << ": " << fixed << setprecision(4) << metrics.exeTimeMilliseconds << "\n";
    cout << left << setw(28) << "Memory Footprint (Bytes)" << ": " << metrics.memoryFootprintBytes << "\n";
    cout << left << setw(28) << "Pointer Overhead (Bytes)" << ": " << metrics.pointerOverheadBytes << "\n";
    cout << left << setw(28) << "Best Time Complexity" << ": " << metrics.timeComplexityBest << "\n";
    cout << left << setw(28) << "Average Time Complexity" << ": " << metrics.timeComplexityAvg << "\n";
    cout << left << setw(28) << "Worst Time Complexity" << ": " << metrics.timeComplexityWorst << "\n";
    cout << left << setw(28) << "Space Complexity" << ": " << metrics.spaceComplexity << "\n";
    cout << left << setw(28) << "Access Pattern" << ": " << metrics.accessComplexity << "\n";
    cout << "==============================================================================================================\n";
}

inline void displaySortingComparisonTable(
    const SortPerformanceMetrics& bubble,
    const SortPerformanceMetrics& quick,
    const SortPerformanceMetrics& merge
) {
    cout << "\n==============================================================================================================\n";
    cout << "                                  LINKED LIST SORTING ALGORITHM COMPARISON\n";
    cout << "==============================================================================================================\n";
    cout << " Dataset   : " << left << setw(28) << bubble.datasetName
         << " | Criterion: " << left << setw(28) << bubble.criterionName
         << " | Order: " << bubble.orderName << "\n";
    cout << "--------------------------------------------------------------------------------------------------------------\n";
    cout << left << setw(32) << "Algorithm"
         << right << setw(12) << "Records"
         << setw(16) << "Comparisons"
         << setw(12) << "Moves"
         << setw(12) << "Time (us)"
         << setw(12) << "Memory (B)"
         << setw(12) << "Pointer O/H" << "\n";
    cout << "--------------------------------------------------------------------------------------------------------------\n";

    const SortPerformanceMetrics metrics[3] = {bubble, quick, merge};
    for (int i = 0; i < 3; i++) {
        cout << left << setw(32) << metrics[i].algorithmName
             << right << setw(12) << metrics[i].recordCount
             << setw(16) << metrics[i].comparisons
             << setw(12) << metrics[i].swaps
             << fixed << setprecision(2) << setw(12) << metrics[i].exeTimeMicroseconds
             << setw(12) << metrics[i].memoryFootprintBytes
             << setw(12) << metrics[i].pointerOverheadBytes << "\n";
    }
    cout << "==============================================================================================================\n";
}

#endif
