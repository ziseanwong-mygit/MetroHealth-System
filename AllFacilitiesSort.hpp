#ifndef ALL_FACILITIES_SORT_HPP
#define ALL_FACILITIES_SORT_HPP

// AllFacilitiesSort.hpp — Sort all facilities in one go and display a grand total performance table.

#include "BubbleSort.hpp"
#include "QuickSort.hpp"
#include "MergeSort.hpp"

// Collect the metrics from each sorting run and add up to grand total
inline void accumulateMetrics(
    SortPerformanceMetrics& total,
    const SortPerformanceMetrics& single,
    bool firstFacility
) {
    total.recordCount          += single.recordCount;
    total.comparisons          += single.comparisons;
    total.swaps                += single.swaps;
    total.exeTimeMicroseconds  += single.exeTimeMicroseconds;
    total.exeTimeMilliseconds  += single.exeTimeMilliseconds;
    total.memoryFootprintBytes += single.memoryFootprintBytes;
    total.pointerOverheadBytes += single.pointerOverheadBytes;

    // Copy descriptive labels once from the first facility (they are identical for all)
    if (firstFacility) {
        total.algorithmName       = single.algorithmName;
        total.criterionName       = single.criterionName;
        total.orderName           = single.orderName;
        total.timeComplexityBest  = single.timeComplexityBest;
        total.timeComplexityAvg   = single.timeComplexityAvg;
        total.timeComplexityWorst = single.timeComplexityWorst;
        total.spaceComplexity     = single.spaceComplexity;
        total.accessComplexity    = single.accessComplexity;
    }
}

// Console interface to display grand total performance for all 3 facilities sort
inline void displayGrandTotalTable(
    const SortPerformanceMetrics& totalArr,
    const SortPerformanceMetrics& totalLL
) {
    cout << "\n============================================================================================================\n";
    cout << "               GRAND TOTAL SORTING PERFORMANCE BENCHMARK (ALL 3 FACILITIES COMBINED)\n";
    cout << "============================================================================================================\n";
    cout << " Criterion: " << left << setw(32) << totalArr.criterionName
         << " | Order: " << totalArr.orderName << "\n";
    cout << " Facilities Sorted : Facility A + Facility B + Facility C\n";
    cout << " Combined Records  : " << totalArr.recordCount << " (Array) | " << totalLL.recordCount << " (Linked List)\n";
    cout << "------------------------------------------------------------------------------------------------------------\n";
    cout << left << setw(38) << " Metric / Attribute"
         << left << setw(36) << "Dynamic Array (Grand Total)"
         << left << setw(36) << "Singly Linked List (Grand Total)" << "\n";
    cout << "------------------------------------------------------------------------------------------------------------\n";

    cout << left << setw(38) << " Algorithm Used"
         << left << setw(36) << totalArr.algorithmName
         << left << setw(36) << totalLL.algorithmName << "\n";

    cout << left << setw(38) << " Total Records Sorted"
         << left << setw(36) << totalArr.recordCount
         << left << setw(36) << totalLL.recordCount << "\n";

    cout << "------------------------------------------------------------------------------------------------------------\n";
    cout << " [Theoretical Time & Space Complexity]\n";
    cout << "------------------------------------------------------------------------------------------------------------\n";

    cout << left << setw(38) << " Best-Case Time Complexity"
         << left << setw(36) << totalArr.timeComplexityBest
         << left << setw(36) << totalLL.timeComplexityBest << "\n";

    cout << left << setw(38) << " Average-Case Time Complexity"
         << left << setw(36) << totalArr.timeComplexityAvg
         << left << setw(36) << totalLL.timeComplexityAvg << "\n";

    cout << left << setw(38) << " Worst-Case Time Complexity"
         << left << setw(36) << totalArr.timeComplexityWorst
         << left << setw(36) << totalLL.timeComplexityWorst << "\n";

    cout << left << setw(38) << " Auxiliary Space Complexity"
         << left << setw(36) << totalArr.spaceComplexity
         << left << setw(36) << totalLL.spaceComplexity << "\n";

    cout << left << setw(38) << " Element Access / Traversal"
         << left << setw(36) << totalArr.accessComplexity
         << left << setw(36) << totalLL.accessComplexity << "\n";

    cout << "------------------------------------------------------------------------------------------------------------\n";
    cout << " [Combined Empirical Benchmark (Facility A + B + C)]\n";
    cout << "------------------------------------------------------------------------------------------------------------\n";

    cout << left << setw(38) << " Total Comparisons Made"
         << left << setw(36) << totalArr.comparisons
         << left << setw(36) << totalLL.comparisons << "\n";

    cout << left << setw(38) << " Total Swaps / Data Moves"
         << left << setw(36) << totalArr.swaps
         << left << setw(36) << totalLL.swaps << "\n";

    cout << left << setw(38) << " Total Execution Time (us)"
         << left << setw(36) << (formatDouble(totalArr.exeTimeMicroseconds, 2) + " us")
         << left << setw(36) << (formatDouble(totalLL.exeTimeMicroseconds, 2) + " us") << "\n";

    cout << left << setw(38) << " Total Execution Time (ms)"
         << left << setw(36) << (formatDouble(totalArr.exeTimeMilliseconds, 4) + " ms")
         << left << setw(36) << (formatDouble(totalLL.exeTimeMilliseconds, 4) + " ms") << "\n";

    cout << left << setw(38) << " Total Memory Footprint"
         << left << setw(36) << (to_string(totalArr.memoryFootprintBytes) + " Bytes")
         << left << setw(36) << (to_string(totalLL.memoryFootprintBytes) + " Bytes") << "\n";

    cout << left << setw(38) << " Total Pointer Overhead"
         << left << setw(36) << "0 Bytes (Contiguous Array)"
         << left << setw(36) << (to_string(totalLL.pointerOverheadBytes) + " Bytes (Node* next)") << "\n";

    cout << left << setw(38) << " Cache Locality"
         << left << setw(36) << "High (Contiguous RAM)"
         << left << setw(36) << "Lower (Heap Pointer Traversal)" << "\n";

    cout << "============================================================================================================\n";

    // Grand Total Analysis
    cout << "\n[Grand Total Performance & Complexity Analysis]:\n";
    cout << " 1. Time Complexity Comparison:\n";
    cout << "    - Theoretical Big-O: Both structures share the same Big-O class ("
         << totalArr.timeComplexityAvg << ").\n";
    cout << "    - Practical Difference: Dynamic Array benefits from O(1) direct index access\n"
         << "      and CPU cache locality. Singly Linked List traverses pointers (curr->next),\n"
         << "      causing cache misses and higher per-element overhead.\n";
    cout << " 2. Combined Execution Time & Speedup (All 3 Facilities, N = "
         << totalArr.recordCount << " records):\n";
    if (totalArr.exeTimeMicroseconds < totalLL.exeTimeMicroseconds) {
        double ratio = (totalArr.exeTimeMicroseconds > 0)
            ? (totalLL.exeTimeMicroseconds / totalArr.exeTimeMicroseconds)
            : 1.0;
        cout << "    - Dynamic Array was " << fixed << setprecision(2) << ratio
             << "x faster than Singly Linked List across all 3 facilities.\n";
    } else if (totalLL.exeTimeMicroseconds < totalArr.exeTimeMicroseconds) {
        double ratio = (totalLL.exeTimeMicroseconds > 0)
            ? (totalArr.exeTimeMicroseconds / totalLL.exeTimeMicroseconds)
            : 1.0;
        cout << "    - Singly Linked List was " << fixed << setprecision(2) << ratio
             << "x faster than Dynamic Array across all 3 facilities.\n";
    } else {
        cout << "    - Both data structures exhibited comparable execution timing across all 3 facilities.\n";
    }
    cout << " 3. Combined Space & Pointer Overhead:\n";
    cout << "    - Singly Linked List incurred an extra " << totalLL.pointerOverheadBytes
         << " Bytes of pointer overhead (Node* next) across all 3 facilities combined.\n";
}

// Functions to run individual sorting algorithms without printing its own performance table
// Pass showRecords=true to display the sorted patient records table for that facility
inline void runBubbleSortMetricsOnly(
    const DynamicArray& sourceArr, const SinglyLinkedList& sourceLL,
    const string& facilityName, SortCriterion criterion, SortOrder order,
    SortPerformanceMetrics& outArrMetrics, SortPerformanceMetrics& outLLMetrics,
    bool showRecords = false, int recordLimit = 15
) {
    DynamicArray arrCopy = sourceArr;
    SinglyLinkedList llCopy = sourceLL;
    bubbleSortArray(arrCopy, criterion, order, facilityName, outArrMetrics);
    bubbleSortLinkedList(llCopy, criterion, order, facilityName, outLLMetrics);
    if (showRecords) {
        displaySortedPatients(arrCopy,
            facilityName + " (" + getCriterionLabel(criterion) + ")",
            recordLimit);
    }
}

inline void runQuickSortMetricsOnly(
    const DynamicArray& sourceArr, const SinglyLinkedList& sourceLL,
    const string& facilityName, SortCriterion criterion, SortOrder order,
    SortPerformanceMetrics& outArrMetrics, SortPerformanceMetrics& outLLMetrics,
    bool showRecords = false, int recordLimit = 15
) {
    DynamicArray arrCopy = sourceArr;
    SinglyLinkedList llCopy = sourceLL;
    quickSortArray(arrCopy, criterion, order, facilityName, outArrMetrics);
    quickSortLinkedList(llCopy, criterion, order, facilityName, outLLMetrics);
    if (showRecords) {
        displaySortedPatients(arrCopy,
            facilityName + " (" + getCriterionLabel(criterion) + ")",
            recordLimit);
    }
}

inline void runMergeSortMetricsOnly(
    const DynamicArray& sourceArr, const SinglyLinkedList& sourceLL,
    const string& facilityName, SortCriterion criterion, SortOrder order,
    SortPerformanceMetrics& outArrMetrics, SortPerformanceMetrics& outLLMetrics,
    bool showRecords = false, int recordLimit = 15
) {
    DynamicArray arrCopy = sourceArr;
    SinglyLinkedList llCopy = sourceLL;
    mergeSortArray(arrCopy, criterion, order, facilityName, outArrMetrics);
    mergeSortLinkedList(llCopy, criterion, order, facilityName, outLLMetrics);
    if (showRecords) {
        displaySortedPatients(arrCopy,
            facilityName + " (" + getCriterionLabel(criterion) + ")",
            recordLimit);
    }
}

// Functions that facilitate in sorting all 3 facilities with one algorithm, then display the grand total performance table
inline void runBubbleSortAllFacilities(
    const DynamicArray& facA_Arr, const SinglyLinkedList& facA_LL,
    const DynamicArray& facB_Arr, const SinglyLinkedList& facB_LL,
    const DynamicArray& facC_Arr, const SinglyLinkedList& facC_LL,
    SortCriterion criterion, SortOrder order = ASCENDING,
    int recordLimit = 15
) {
    SortPerformanceMetrics totalArr, totalLL;

    cout << "\n>>> SORTING FACILITY A <<<\n";
    SortPerformanceMetrics aArr, aLL;
    runBubbleSortMetricsOnly(facA_Arr, facA_LL, "Facility A", criterion, order, aArr, aLL, true, recordLimit);
    accumulateMetrics(totalArr, aArr, true);
    accumulateMetrics(totalLL,  aLL,  true);

    cout << "\n>>> SORTING FACILITY B <<<\n";
    SortPerformanceMetrics bArr, bLL;
    runBubbleSortMetricsOnly(facB_Arr, facB_LL, "Facility B", criterion, order, bArr, bLL, true, recordLimit);
    accumulateMetrics(totalArr, bArr, false);
    accumulateMetrics(totalLL,  bLL,  false);

    cout << "\n>>> SORTING FACILITY C <<<\n";
    SortPerformanceMetrics cArr, cLL;
    runBubbleSortMetricsOnly(facC_Arr, facC_LL, "Facility C", criterion, order, cArr, cLL, true, recordLimit);
    accumulateMetrics(totalArr, cArr, false);
    accumulateMetrics(totalLL,  cLL,  false);

    displayGrandTotalTable(totalArr, totalLL);
}

inline void runQuickSortAllFacilities(
    const DynamicArray& facA_Arr, const SinglyLinkedList& facA_LL,
    const DynamicArray& facB_Arr, const SinglyLinkedList& facB_LL,
    const DynamicArray& facC_Arr, const SinglyLinkedList& facC_LL,
    SortCriterion criterion, SortOrder order = ASCENDING,
    int recordLimit = 15
) {
    SortPerformanceMetrics totalArr, totalLL;

    cout << "\n>>> SORTING FACILITY A <<<\n";
    SortPerformanceMetrics aArr, aLL;
    runQuickSortMetricsOnly(facA_Arr, facA_LL, "Facility A", criterion, order, aArr, aLL, true, recordLimit);
    accumulateMetrics(totalArr, aArr, true);
    accumulateMetrics(totalLL,  aLL,  true);

    cout << "\n>>> SORTING FACILITY B <<<\n";
    SortPerformanceMetrics bArr, bLL;
    runQuickSortMetricsOnly(facB_Arr, facB_LL, "Facility B", criterion, order, bArr, bLL, true, recordLimit);
    accumulateMetrics(totalArr, bArr, false);
    accumulateMetrics(totalLL,  bLL,  false);

    cout << "\n>>> SORTING FACILITY C <<<\n";
    SortPerformanceMetrics cArr, cLL;
    runQuickSortMetricsOnly(facC_Arr, facC_LL, "Facility C", criterion, order, cArr, cLL, true, recordLimit);
    accumulateMetrics(totalArr, cArr, false);
    accumulateMetrics(totalLL,  cLL,  false);

    displayGrandTotalTable(totalArr, totalLL);
}

inline void runMergeSortAllFacilities(
    const DynamicArray& facA_Arr, const SinglyLinkedList& facA_LL,
    const DynamicArray& facB_Arr, const SinglyLinkedList& facB_LL,
    const DynamicArray& facC_Arr, const SinglyLinkedList& facC_LL,
    SortCriterion criterion, SortOrder order = ASCENDING,
    int recordLimit = 15
) {
    SortPerformanceMetrics totalArr, totalLL;

    cout << "\n>>> SORTING FACILITY A <<<\n";
    SortPerformanceMetrics aArr, aLL;
    runMergeSortMetricsOnly(facA_Arr, facA_LL, "Facility A", criterion, order, aArr, aLL, true, recordLimit);
    accumulateMetrics(totalArr, aArr, true);
    accumulateMetrics(totalLL,  aLL,  true);

    cout << "\n>>> SORTING FACILITY B <<<\n";
    SortPerformanceMetrics bArr, bLL;
    runMergeSortMetricsOnly(facB_Arr, facB_LL, "Facility B", criterion, order, bArr, bLL, true, recordLimit);
    accumulateMetrics(totalArr, bArr, false);
    accumulateMetrics(totalLL,  bLL,  false);

    cout << "\n>>> SORTING FACILITY C <<<\n";
    SortPerformanceMetrics cArr, cLL;
    runMergeSortMetricsOnly(facC_Arr, facC_LL, "Facility C", criterion, order, cArr, cLL, true, recordLimit);
    accumulateMetrics(totalArr, cArr, false);
    accumulateMetrics(totalLL,  cLL,  false);

    displayGrandTotalTable(totalArr, totalLL);
}

#endif
