#ifndef SEARCH_UTILS_ARRAY_HPP
#define SEARCH_UTILS_ARRAY_HPP

#include "SearchingArray.hpp"
#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

// --- Helper Functions for Array Search Performance Tables ---

inline void printSearchAnalysisNote() {
    cout << "\n[Array Search Analysis Note]\n";
    cout << "- Unsorted array searches use sequential linear traversal with O(N) comparisons.\n";
    cout << "- Sorted arrays allow O(1) random indexing, enabling O(log N) Binary Search and O(sqrt(N)) Jump Search.\n";
    cout << "- Contiguous memory layout provides 0-byte pointer overhead and optimal CPU cache performance.\n";
}

// 1. Array: Unsorted vs. Sorted Search Comparison Table
inline void printSearchComparison(const SearchResultArray& unsortedRes, const SearchResultArray& sortedRes) {
    cout << "\n====================================================================================================================================================\n";
    cout << "                                     SEARCH PERFORMANCE COMPARISON (UNSORTED vs SORTED)                                                             \n";
    cout << "====================================================================================================================================================\n";
    cout << left << setw(50) << "Algorithm Name" 
         << left << setw(14) << "Time Cmplx"
         << left << setw(14) << "Space Cmplx"
         << right << setw(14) << "Comparisons" 
         << setw(14) << "Time (us)" 
         << setw(16) << "Memory (Bytes)" 
         << setw(16) << "Pointer O/H (B)"
         << setw(10) << "Matches" << "\n";
    cout << "----------------------------------------------------------------------------------------------------------------------------------------------------\n";
    cout << left << setw(50) << unsortedRes.algorithmName
         << left << setw(14) << unsortedRes.timeComplexity
         << left << setw(14) << unsortedRes.spaceComplexity
         << right << setw(14) << unsortedRes.comparisons
         << fixed << setprecision(2) << setw(14) << unsortedRes.executionTimeUs
         << setw(16) << unsortedRes.memoryFootprintBytes
         << setw(16) << unsortedRes.pointerOverheadBytes
         << setw(10) << unsortedRes.matches.getSize() << "\n";
    cout << left << setw(50) << sortedRes.algorithmName
         << left << setw(14) << sortedRes.timeComplexity
         << left << setw(14) << sortedRes.spaceComplexity
         << right << setw(14) << sortedRes.comparisons
         << fixed << setprecision(2) << setw(14) << sortedRes.executionTimeUs
         << setw(16) << sortedRes.memoryFootprintBytes
         << setw(16) << sortedRes.pointerOverheadBytes
         << setw(10) << sortedRes.matches.getSize() << "\n";
    cout << "====================================================================================================================================================\n";
    printSearchAnalysisNote();
}

// 2. Single Search Performance Table (for Care Type or standalone searches)
inline void printSearchPerformanceSingle(const SearchResultArray& res) {
    cout << "\n====================================================================================================================================================\n";
    cout << "                                                 SEARCH PERFORMANCE SUMMARY (ARRAY)                                                                 \n";
    cout << "====================================================================================================================================================\n";
    cout << left << setw(50) << "Algorithm Name" 
         << left << setw(14) << "Time Cmplx"
         << left << setw(14) << "Space Cmplx"
         << right << setw(14) << "Comparisons" 
         << setw(14) << "Time (us)" 
         << setw(16) << "Memory (Bytes)" 
         << setw(16) << "Pointer O/H (B)"
         << setw(10) << "Matches" << "\n";
    cout << "----------------------------------------------------------------------------------------------------------------------------------------------------\n";
    cout << left << setw(50) << res.algorithmName
         << left << setw(14) << res.timeComplexity
         << left << setw(14) << res.spaceComplexity
         << right << setw(14) << res.comparisons
         << fixed << setprecision(2) << setw(14) << res.executionTimeUs
         << setw(16) << res.memoryFootprintBytes
         << setw(16) << res.pointerOverheadBytes
         << setw(10) << res.matches.getSize() << "\n";
    cout << "====================================================================================================================================================\n";
    printSearchAnalysisNote();
}

// 3. Helper to combine all 3 facilities into a single DynamicArray for cross-facility searching
inline DynamicArray combineAllFacilities(
    const DynamicArray& facilityA,
    const DynamicArray& facilityB,
    const DynamicArray& facilityC
) {
    DynamicArray combined(facilityA.getSize() + facilityB.getSize() + facilityC.getSize());
    for (int i = 0; i < facilityA.getSize(); i++) {
        combined.pushBack(facilityA[i]);
    }
    for (int i = 0; i < facilityB.getSize(); i++) {
        combined.pushBack(facilityB[i]);
    }
    for (int i = 0; i < facilityC.getSize(); i++) {
        combined.pushBack(facilityC[i]);
    }
    return combined;
}

#endif
