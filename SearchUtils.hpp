#ifndef SEARCH_UTILS_HPP
#define SEARCH_UTILS_HPP

#include "SearchingArray.hpp"
#include "SearchingLL.hpp"
#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

// --- Helper Functions for Search Performance Tables ---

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

// 2. Linked List: Unsorted vs. Sorted Search Comparison Table
inline void printSearchComparisonLL(const SearchResultLL& unsortedRes, const SearchResultLL& sortedRes) {
    cout << "\n====================================================================================================================================\n";
    cout << "                                SEARCH PERFORMANCE COMPARISON (UNSORTED vs SORTED - LINKED LIST)                                    \n";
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

// 3. Single Search Performance Table (for Care Type or standalone searches)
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

inline void printSearchPerformanceSingleLL(const SearchResultLL& res) {
    cout << "\n====================================================================================================================================\n";
    cout << "                                             SEARCH PERFORMANCE SUMMARY (LINKED LIST)                                               \n";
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

// 4. Head-to-Head Benchmark: Array vs Linked List (Unsorted & Sorted)
inline void printHeadToHeadBenchmark(const SearchResultArray& arrUnsorted, const SearchResultArray& arrSorted,
                                     const SearchResultLL& llUnsorted, const SearchResultLL& llSorted) {
    cout << "\n====================================================================================================================================\n";
    cout << "                                     HEAD-TO-HEAD BENCHMARK: ARRAY vs SINGLY LINKED LIST                                            \n";
    cout << "====================================================================================================================================\n";
    cout << left << setw(56) << "Algorithm & Structure"
         << right << setw(14) << "Comparisons" 
         << setw(16) << "Time (us)" 
         << setw(18) << "Memory (Bytes)" 
         << setw(18) << "Pointer O/H (B)" 
         << setw(10) << "Matches" << "\n";
    cout << "------------------------------------------------------------------------------------------------------------------------------------\n";
    // Unsorted comparison
    cout << left << setw(56) << arrUnsorted.algorithmName
         << right << setw(14) << arrUnsorted.comparisons
         << fixed << setprecision(2) << setw(16) << arrUnsorted.executionTimeUs
         << setw(18) << arrUnsorted.memoryFootprintBytes
         << setw(18) << arrUnsorted.pointerOverheadBytes
         << setw(10) << arrUnsorted.matches.getSize() << "\n";
    cout << left << setw(56) << llUnsorted.algorithmName
         << right << setw(14) << llUnsorted.comparisons
         << fixed << setprecision(2) << setw(16) << llUnsorted.executionTimeUs
         << setw(18) << llUnsorted.memoryFootprintBytes
         << setw(18) << llUnsorted.pointerOverheadBytes
         << setw(10) << llUnsorted.matches.getSize() << "\n";
    cout << "------------------------------------------------------------------------------------------------------------------------------------\n";
    // Sorted comparison
    cout << left << setw(56) << arrSorted.algorithmName
         << right << setw(14) << arrSorted.comparisons
         << fixed << setprecision(2) << setw(16) << arrSorted.executionTimeUs
         << setw(18) << arrSorted.memoryFootprintBytes
         << setw(18) << arrSorted.pointerOverheadBytes
         << setw(10) << arrSorted.matches.getSize() << "\n";
    cout << left << setw(56) << llSorted.algorithmName
         << right << setw(14) << llSorted.comparisons
         << fixed << setprecision(2) << setw(16) << llSorted.executionTimeUs
         << setw(18) << llSorted.memoryFootprintBytes
         << setw(18) << llSorted.pointerOverheadBytes
         << setw(10) << llSorted.matches.getSize() << "\n";
    cout << "====================================================================================================================================\n";

    // Summary Insights & Architectural Trade-offs (Task 8b & 8c)
    cout << "\n[Performance & Architectural Trade-off Analysis - Tasks 8b & 8c]:\n";
    cout << " 1. Algorithmic Complexity & Indexing Advantage:\n";
    cout << "    - Dynamic Array: Supports O(1) random indexing, enabling Binary Search (O(log N)) and Jump Search (O(sqrt(N))).\n"
         << "      Midpoint access requires a single pointer calculation: arr[mid].\n";
    cout << "    - Singly Linked List: Lacks random indexing; advancing to node k requires O(K) pointer hops.\n"
         << "      Consequently, Binary Search on a singly linked list degrades to O(N log N). Therefore, the optimal\n"
         << "      strategy for sorted linked lists is Linear Search with Early-Exit / Fast-Skip (O(K)).\n";
    cout << " 2. CPU Cache Locality vs. Pointer Chasing:\n";
    cout << "    - Contiguous Array: Stores records sequentially in contiguous memory blocks. Hardware cache line prefetchers\n"
         << "      load adjacent patient records into L1/L2 cache before comparison, resulting in minimal cache misses.\n";
    cout << "    - Singly Linked List: Nodes are heap-allocated non-contiguously. Traversing next pointers causes frequent\n"
         << "      CPU pipeline stalls and cache misses (pointer chasing).\n";
    cout << " 3. Memory Footprint & Pointer Overhead:\n";
    cout << "    - Dynamic Array incurs 0 Bytes of per-record pointer overhead (100% data payload).\n";
    cout << "    - Singly Linked List incurs 8 Bytes per node pointer overhead (on 64-bit systems) in addition to\n"
         << "      individual heap allocation metadata overhead.\n";
    cout << " 4. Clinical Trade-Off Summary:\n";
    cout << "    - Dynamic Array is superior for read-intensive lookups, batch searching, and sorted range queries.\n"
         << "    - Singly Linked List is advantageous in dynamic clinical environments requiring frequent O(1) insertions\n"
         << "      or deletions at the head/middle without memory reallocation or array shifting.\n";
    cout << "======================================================================================================================================\n";
}

#endif
