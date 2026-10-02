#ifndef SORT_UTILS_LL_HPP
#define SORT_UTILS_LL_HPP

#include "../Patient.hpp"
#include "SinglyLinkedList.hpp"

#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#include <chrono>

using namespace std;

// ---------------------------------------------Enumerations---------------------------------------------

// For sorting by specific attribute and order
enum SortCriterion {
    SORT_BY_AGE,
    SORT_BY_VISIT_DURATION,
    SORT_BY_TOTAL_COST
};

enum SortOrder {
    ASCENDING,
    DESCENDING
};

// -------------------------------------------- - Structures-------------------------------------------- -

// For the sorting performance metrics to collect key metrics like time complexity, execution time and memory overhead
struct SortPerformanceMetrics {
    string algorithmName;
    string datasetName;
    string criterionName;
    string orderName;
    int recordCount; // Number of patient records sorted
    long long comparisons; // Number of element comparison operations
    long long swaps; // Number of swap operations performed
    double exeTimeMicroseconds;
    double exeTimeMilliseconds;
    size_t memoryFootprintBytes; // Total memory footprint in bytes (including data structure overhead)
    size_t pointerOverheadBytes; // Additional memory overhead for linked list node pointers (if applicable)

    string timeComplexityBest;
    string timeComplexityAvg;
    string timeComplexityWorst;
    string spaceComplexity;
    string accessComplexity;

    SortPerformanceMetrics() : recordCount(0), comparisons(0), swaps(0),
        exeTimeMicroseconds(0.0), exeTimeMilliseconds(0.0),
        memoryFootprintBytes(0), pointerOverheadBytes(0),
        timeComplexityBest("N/A"), timeComplexityAvg("N/A"),
        timeComplexityWorst("N/A"), spaceComplexity("N/A"),
        accessComplexity("N/A") {
    }
};

// ---------------------------------------------Helper Functions---------------------------------------------

// Format double values with a specified precision to make the output value more readable
inline string formatDouble(double val, int precision = 2) {
    ostringstream oss;
    oss << fixed << setprecision(precision) << val;
    return oss.str();
}

// Get human-readable labels for sorting criteria and order
inline string getCriterionLabel(SortCriterion criterion) {
    switch (criterion) {
    case SORT_BY_AGE:
        return "Age";
    case SORT_BY_VISIT_DURATION:
        return "Visit Duration (Length of Stay)";
    case SORT_BY_TOTAL_COST:
        return "Total Medical Cost";
    default:
        return "Unknown";
    }
}

inline string getOrderLabel(SortOrder order) {
    return (order == ASCENDING) ? "Ascending" : "Descending";
}

// ---------------------------------------------Comparator Functions---------------------------------------------

// To evaluate whether two patient records (Patient 1 and 2) should be swapped based on the selected sorting criterion and order.
// Used by bubble sort.
inline bool shouldSwapPatients(
    const Patient& patient1, const Patient& patient2, SortCriterion criterion, SortOrder order = ASCENDING
) {
    if (order == ASCENDING) {
        switch (criterion) {
        case SORT_BY_AGE:
            return patient1.age > patient2.age;
            return patient1.age > patient2.age;
        case SORT_BY_VISIT_DURATION:
            return patient1.lengthOfStay > patient2.lengthOfStay;
        case SORT_BY_TOTAL_COST:
            return patient1.totalCost > patient2.totalCost;
        }
    }
    else { // DESCENDING
        switch (criterion) {
        case SORT_BY_AGE:
            return patient1.age < patient2.age;
        case SORT_BY_VISIT_DURATION:
            return patient1.lengthOfStay < patient2.lengthOfStay;
        case SORT_BY_TOTAL_COST:
            return patient1.totalCost < patient2.totalCost;
        }
    }
    return false;
}

// Returns the numeric sort key for a patient based on the selected criterion.
// Used by comesBefore() function to compare two patients.
inline double getPatientKey(const Patient& p, SortCriterion criterion) {
    switch (criterion) {
    case SORT_BY_AGE:
        return (double)p.age;
    case SORT_BY_VISIT_DURATION:
        return (double)p.lengthOfStay;
    case SORT_BY_TOTAL_COST:
        return p.totalCost;
    default:
        return 0.0;
    }
}

// Returns true if Patient 1 should come BEFORE Patient 2 in the final sorted order.
// Used by quick sort and merge sort.
inline bool comesBefore(
    const Patient& patient1, const Patient& patient2, SortCriterion criterion, SortOrder order
) {
    double keyA = getPatientKey(patient1, criterion);
    double keyB = getPatientKey(patient2, criterion);
    return (order == ASCENDING) ? (keyA < keyB) : (keyA > keyB);
}

// ----------------------------------Console Display (Singly Linked List)----------------------------------

inline void displaySortedPatientsLL(const SinglyLinkedList& list, const string& title, int limit = 15) {
    cout << "\n==========================================================================================\n";
    cout << "          SORTED PATIENT LIST (Singly Linked List - First " << limit << " records): " << title << "\n";
    cout << "==========================================================================================\n";
    cout << left << setw(12) << "Patient ID"
        << right << setw(6) << "Age"
        << left << setw(20) << "  Care Type"
        << right << setw(10) << "Stay(hrs)"
        << setw(14) << "Rate(MYR)"
        << setw(10) << "Visits"
        << setw(16) << "Total Cost(MYR)" << "\n";
    cout << "------------------------------------------------------------------------------------------\n";

    int count = 0;
    Node* curr = list.getHead();
    while (curr != nullptr && count < limit) {
        const Patient& p = curr->data;
        cout << left << setw(12) << p.patientID
            << right << setw(6) << p.age
            << "  " << left << setw(18) << p.careType
            << right << setw(10) << p.lengthOfStay
            << fixed << setprecision(2)
            << setw(14) << p.baseCostPerHour
            << setw(10) << p.visitsPerYear
            << setw(16) << p.totalCost << "\n";
        curr = curr->next;
        count++;
    }
    cout << "------------------------------------------------------------------------------------------\n";
    cout << "Total records: " << list.getSize() << "\n";
}

// ----------------------------------Console Display (Sorting Performance)----------------------------------

// Displays the performance table of specific sorting algorithm for dynamic array.
inline void displaySortingComparisonTable(const SortPerformanceMetrics& llMetrics) {
    cout << "\n============================================================================================================\n";
    cout << "                     SORTING PERFORMANCE BENCHMARK TABLE - SINGLY LINKED LIST\n";
    cout << "============================================================================================================\n";
    cout << " Dataset: " << left << setw(18) << llMetrics.datasetName
        << " | Criterion: " << left << setw(28) << llMetrics.criterionName
        << " | Order: " << llMetrics.orderName << "\n";
    cout << " Total Records Sorted: " << llMetrics.recordCount << "\n";
    cout << "------------------------------------------------------------------------------------------------------------\n";
    cout << left << setw(38) << " Metric / Attribute" << "\n";
    cout << "------------------------------------------------------------------------------------------------------------\n";

    cout << left << setw(38) << " Algorithm Implemented"
        << left << setw(36) << llMetrics.algorithmName << "\n";

    cout << left << setw(38) << " Total Records"
        << left << setw(36) << llMetrics.recordCount << "\n";

    cout << "------------------------------------------------------------------------------------------------------------\n";
    cout << " [Theoretical Time & Space Complexity]\n";
    cout << "------------------------------------------------------------------------------------------------------------\n";
    cout << left << setw(38) << " Best-Case Time Complexity"
        << left << setw(36) << llMetrics.timeComplexityBest << "\n";

    cout << left << setw(38) << " Average-Case Time Complexity"
        << left << setw(36) << llMetrics.timeComplexityAvg << "\n";

    cout << left << setw(38) << " Worst-Case Time Complexity"
        << left << setw(36) << llMetrics.timeComplexityWorst << "\n";

    cout << left << setw(38) << " Auxiliary Space Complexity"
        << left << setw(36) << llMetrics.spaceComplexity << "\n";

    cout << left << setw(38) << " Element Access / Traversal"
        << left << setw(36) << llMetrics.accessComplexity << "\n";

    cout << "------------------------------------------------------------------------------------------------------------\n";
    cout << " [Empirical Benchmark & Hardware Utilization]\n";
    cout << "------------------------------------------------------------------------------------------------------------\n";
    cout << left << setw(38) << " Comparisons Made"
        << left << setw(36) << llMetrics.comparisons << "\n";

    cout << left << setw(38) << " Swaps / Data Moves"
        << left << setw(36) << llMetrics.swaps << "\n";

    cout << left << setw(38) << " Execution Time (Microseconds)"
        << left << setw(36) << (formatDouble(llMetrics.exeTimeMicroseconds, 2) + " us") << "\n";

    cout << left << setw(38) << " Execution Time (Milliseconds)"
        << left << setw(36) << (formatDouble(llMetrics.exeTimeMilliseconds, 4) + " ms") << "\n";

    cout << left << setw(38) << " Memory Footprint (Total)"
        << left << setw(36) << (to_string(llMetrics.memoryFootprintBytes) + " Bytes") << "\n";

    cout << left << setw(38) << " Node Pointer Overhead"
        << left << setw(36) << "0 Bytes (Contiguous Array)" << "\n";

    cout << left << setw(38) << " Cache Locality"
        << left << setw(36) << "High (Contiguous RAM)" << "\n";

    cout << "============================================================================================================\n";


#endif
