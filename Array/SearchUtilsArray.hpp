#ifndef SEARCH_UTILS_ARRAY_HPP
#define SEARCH_UTILS_ARRAY_HPP

#include "SearchingArray.hpp"
#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

// --- Helper Functions for Array Search Performance Tables ---

// 1. Array: Unsorted vs. Sorted Search Comparison Table
inline void printSearchComparison(const SearchResultArray& unsortedRes, const SearchResultArray& sortedRes) {
    cout << "\n====================================================================================================================================\n";
    cout << "                                     SEARCH PERFORMANCE COMPARISON (UNSORTED vs SORTED)                                             \n";
    cout << "====================================================================================================================================\n";
    cout << left << setw(56) << "Algorithm Name" 
         << right << setw(14) << "Comparisons" 
         << setw(16) << "Time (us)" 
         << setw(18) << "Memory (Bytes)" 
         << setw(18) << "Pointer O/H (B)"
         << setw(10) << "Matches" << "\n";
    cout << "------------------------------------------------------------------------------------------------------------------------------------\n";
    cout << left << setw(56) << unsortedRes.algorithmName
         << right << setw(14) << unsortedRes.comparisons
         << fixed << setprecision(2) << setw(16) << unsortedRes.executionTimeUs
         << setw(18) << unsortedRes.memoryFootprintBytes
         << setw(18) << unsortedRes.pointerOverheadBytes
         << setw(10) << unsortedRes.matches.getSize() << "\n";
    cout << left << setw(56) << sortedRes.algorithmName
         << right << setw(14) << sortedRes.comparisons
         << fixed << setprecision(2) << setw(16) << sortedRes.executionTimeUs
         << setw(18) << sortedRes.memoryFootprintBytes
         << setw(18) << sortedRes.pointerOverheadBytes
         << setw(10) << sortedRes.matches.getSize() << "\n";
    cout << "====================================================================================================================================\n";
}

// 2. Single Search Performance Table (for Care Type or standalone searches)
inline void printSearchPerformanceSingle(const SearchResultArray& res) {
    cout << "\n====================================================================================================================================\n";
    cout << "                                                 SEARCH PERFORMANCE SUMMARY (ARRAY)                                                 \n";
    cout << "====================================================================================================================================\n";
    cout << left << setw(56) << "Algorithm Name" 
         << right << setw(14) << "Comparisons" 
         << setw(16) << "Time (us)" 
         << setw(18) << "Memory (Bytes)" 
         << setw(18) << "Pointer O/H (B)"
         << setw(10) << "Matches" << "\n";
    cout << "------------------------------------------------------------------------------------------------------------------------------------\n";
    cout << left << setw(56) << res.algorithmName
         << right << setw(14) << res.comparisons
         << fixed << setprecision(2) << setw(16) << res.executionTimeUs
         << setw(18) << res.memoryFootprintBytes
         << setw(18) << res.pointerOverheadBytes
         << setw(10) << res.matches.getSize() << "\n";
    cout << "====================================================================================================================================\n";
}

#endif
