#ifndef SEARCH_UTILS_HPP
#define SEARCH_UTILS_HPP

#include "Searching.hpp"
#include <iomanip>
#include <iostream>
using namespace std;

inline void printSearchComparison(const SearchResult& unsortedResult, const SearchResult& sortedResult) {
    cout << "\n========================================================================================================================\n";
    cout << "                         SEARCH PERFORMANCE COMPARISON - SINGLY LINKED LIST\n";
    cout << "========================================================================================================================\n";
    cout << left << setw(56) << "Algorithm Name"
         << right << setw(14) << "Comparisons"
         << setw(16) << "Time (us)"
         << setw(18) << "Memory (Bytes)"
         << setw(18) << "Pointer O/H"
         << setw(10) << "Matches" << "\n";
    cout << "------------------------------------------------------------------------------------------------------------------------\n";

    const SearchResult* results[2] = {&unsortedResult, &sortedResult};
    for (int i = 0; i < 2; i++) {
        const SearchResult& result = *results[i];
        cout << left << setw(56) << result.algorithmName
             << right << setw(14) << result.comparisons
             << fixed << setprecision(2) << setw(16) << result.executionTimeUs
             << setw(18) << result.memoryFootprintBytes
             << setw(18) << result.pointerOverheadBytes
             << setw(10) << result.matches.getSize() << "\n";
    }
    cout << "========================================================================================================================\n";
}

inline void printSearchPerformanceSingle(const SearchResult& result) {
    cout << "\n========================================================================================================================\n";
    cout << "                         SEARCH PERFORMANCE SUMMARY - SINGLY LINKED LIST\n";
    cout << "========================================================================================================================\n";
    cout << left << setw(56) << "Algorithm Name"
         << right << setw(14) << "Comparisons"
         << setw(16) << "Time (us)"
         << setw(18) << "Memory (Bytes)"
         << setw(18) << "Pointer O/H"
         << setw(10) << "Matches" << "\n";
    cout << "------------------------------------------------------------------------------------------------------------------------\n";
    cout << left << setw(56) << result.algorithmName
         << right << setw(14) << result.comparisons
         << fixed << setprecision(2) << setw(16) << result.executionTimeUs
         << setw(18) << result.memoryFootprintBytes
         << setw(18) << result.pointerOverheadBytes
         << setw(10) << result.matches.getSize() << "\n";
    cout << "========================================================================================================================\n";
}

inline void printSearchAnalysisNote() {
    cout << "\n[Linked List Search Analysis]\n";
    cout << "- Unsorted linked-list searches use sequential linear traversal.\n";
    cout << "- Sorted linked lists can stop early once the target range has been passed.\n";
    cout << "- A singly linked list has no direct indexing, so binary search is not appropriate.\n";
    cout << "- Each node stores a next pointer, creating additional pointer memory overhead.\n";
}

#endif
