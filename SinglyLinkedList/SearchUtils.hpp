#ifndef SEARCH_UTILS_HPP
#define SEARCH_UTILS_HPP

#include "Searching.hpp"
#include <iomanip>
#include <iostream>
using namespace std;

inline void printSearchAnalysisNote() {
    cout << "\n[Linked List Search Analysis Note]\n";
    cout << "- Unsorted linked-list searches use sequential linear traversal with O(N) comparisons.\n";
    cout << "- Sorted linked lists allow early exit once the target range is passed, reducing average comparisons.\n";
    cout << "- A singly linked list lacks direct random indexing (O(N) access), so Binary/Jump search cannot be applied.\n";
    cout << "- Each node stores a next pointer, resulting in 8-byte pointer overhead per record.\n";
}

inline void printSearchComparison(const SearchResult& unsortedResult, const SearchResult& sortedResult) {
    cout << "\n==========================================================================================================================================================\n";
    cout << "                                                    SEARCH PERFORMANCE COMPARISON - SINGLY LINKED LIST                                                    \n";
    cout << "==========================================================================================================================================================\n";
    cout << left << setw(54) << "Algorithm Name"
         << left << setw(18) << "Time Cmplx"
         << left << setw(14) << "Space Cmplx"
         << right << setw(14) << "Comparisons"
         << setw(14) << "Time (us)"
         << setw(16) << "Memory (Bytes)"
         << setw(14) << "Pointer O/H"
         << setw(10) << "Matches" << "\n";
    cout << "----------------------------------------------------------------------------------------------------------------------------------------------------------\n";

    const SearchResult* results[2] = {&unsortedResult, &sortedResult};
    for (int i = 0; i < 2; i++) {
        const SearchResult& result = *results[i];
        cout << left << setw(54) << result.algorithmName
             << left << setw(18) << result.timeComplexity
             << left << setw(14) << result.spaceComplexity
             << right << setw(14) << result.comparisons
             << fixed << setprecision(2) << setw(14) << result.executionTimeUs
             << setw(16) << result.memoryFootprintBytes
             << setw(14) << result.pointerOverheadBytes
             << setw(10) << result.matches.getSize() << "\n";
    }
    cout << "==========================================================================================================================================================\n";
    printSearchAnalysisNote();
}

inline void printSearchPerformanceSingle(const SearchResult& result) {
    cout << "\n==========================================================================================================================================================\n";
    cout << "                                                     SEARCH PERFORMANCE SUMMARY - SINGLY LINKED LIST                                                      \n";
    cout << "==========================================================================================================================================================\n";
    cout << left << setw(54) << "Algorithm Name"
         << left << setw(18) << "Time Cmplx"
         << left << setw(14) << "Space Cmplx"
         << right << setw(14) << "Comparisons"
         << setw(14) << "Time (us)"
         << setw(16) << "Memory (Bytes)"
         << setw(14) << "Pointer O/H"
         << setw(10) << "Matches" << "\n";
    cout << "----------------------------------------------------------------------------------------------------------------------------------------------------------\n";
    cout << left << setw(54) << result.algorithmName
         << left << setw(18) << result.timeComplexity
         << left << setw(14) << result.spaceComplexity
         << right << setw(14) << result.comparisons
         << fixed << setprecision(2) << setw(14) << result.executionTimeUs
         << setw(16) << result.memoryFootprintBytes
         << setw(14) << result.pointerOverheadBytes
         << setw(10) << result.matches.getSize() << "\n";
    cout << "==========================================================================================================================================================\n";
    printSearchAnalysisNote();
}

// Helper function to combine records from all 3 facilities into a single SinglyLinkedList
inline SinglyLinkedList combineAllFacilities(
    const SinglyLinkedList& facilityA,
    const SinglyLinkedList& facilityB,
    const SinglyLinkedList& facilityC
) {
    SinglyLinkedList combined;
    Node* curr = facilityA.getHead();
    while (curr != nullptr) {
        combined.pushBack(curr->data);
        curr = curr->next;
    }
    curr = facilityB.getHead();
    while (curr != nullptr) {
        combined.pushBack(curr->data);
        curr = curr->next;
    }
    curr = facilityC.getHead();
    while (curr != nullptr) {
        combined.pushBack(curr->data);
        curr = curr->next;
    }
    return combined;
}

#endif
