#ifndef ALL_FACILITIES_SORT_LL_HPP
#define ALL_FACILITIES_SORT_LL_HPP

#include "BubbleSortLL.hpp"
#include "QuickSortLL.hpp"
#include "MergeSortLL.hpp"

// Collect the metrics from each sorting run and add up to grand total
inline void accumulateMetrics(
    SortPerformanceMetrics& total, const SortPerformanceMetrics& single, bool firstFacility
) {
    total.recordCount += single.recordCount;
    total.comparisons += single.comparisons;
    total.swaps += single.swaps;
    total.exeTimeMicroseconds += single.exeTimeMicroseconds;
    total.exeTimeMilliseconds += single.exeTimeMilliseconds;
    total.memoryFootprintBytes += single.memoryFootprintBytes;
    total.pointerOverheadBytes += single.pointerOverheadBytes;

    // Copy descriptive labels once from the first facility (they are identical for all)
    if (firstFacility) {
        total.algorithmName = single.algorithmName;
        total.criterionName = single.criterionName;
        total.orderName = single.orderName;
        total.timeComplexityBest = single.timeComplexityBest;
        total.timeComplexityAvg = single.timeComplexityAvg;
        total.timeComplexityWorst = single.timeComplexityWorst;
        total.spaceComplexity = single.spaceComplexity;
        total.accessComplexity = single.accessComplexity;
    }
}

// Console interface to display grand total performance for all 3 facilities sort
inline void displayGrandTotalTable(const SortPerformanceMetrics& totalLL
) {
    cout << "\n============================================================================================================\n";
    cout << "               GRAND TOTAL SORTING PERFORMANCE BENCHMARK (ALL 3 FACILITIES COMBINED)\n";
    cout << "============================================================================================================\n";
    cout << " Criterion: " << left << setw(32) << totalLL.criterionName
        << " | Order: " << totalLL.orderName << "\n";
    cout << " Facilities Sorted : Facility A + Facility B + Facility C\n";
    cout << " Combined Records  : " << totalLL.recordCount << " (Linked List)\n";
    cout << "------------------------------------------------------------------------------------------------------------\n";
    cout << left << setw(38) << " Metric / Attribute" << "\n";
    cout << "------------------------------------------------------------------------------------------------------------\n";

    cout << left << setw(38) << " Algorithm Used"
        << left << setw(36) << totalLL.algorithmName << "\n";

    cout << left << setw(38) << " Total Records Sorted"
        << left << setw(36) << totalLL.recordCount << "\n";

    cout << "------------------------------------------------------------------------------------------------------------\n";
    cout << " [Theoretical Time & Space Complexity]\n";
    cout << "------------------------------------------------------------------------------------------------------------\n";

    cout << left << setw(38) << " Best-Case Time Complexity"
        << left << setw(36) << totalLL.timeComplexityBest << "\n";

    cout << left << setw(38) << " Average-Case Time Complexity"
        << left << setw(36) << totalLL.timeComplexityAvg << "\n";

    cout << left << setw(38) << " Worst-Case Time Complexity"
        << left << setw(36) << totalLL.timeComplexityWorst << "\n";

    cout << left << setw(38) << " Auxiliary Space Complexity"
        << left << setw(36) << totalLL.spaceComplexity << "\n";

    cout << left << setw(38) << " Element Access / Traversal"
        << left << setw(36) << totalLL.accessComplexity << "\n";

    cout << "------------------------------------------------------------------------------------------------------------\n";
    cout << " [Combined Empirical Benchmark (Facility A + B + C)]\n";
    cout << "------------------------------------------------------------------------------------------------------------\n";

    cout << left << setw(38) << " Total Comparisons Made"
        << left << setw(36) << totalLL.comparisons << "\n";

    cout << left << setw(38) << " Total Swaps / Data Moves"
        << left << setw(36) << totalLL.swaps << "\n";

    cout << left << setw(38) << " Total Execution Time (us)"
        << left << setw(36) << (formatDouble(totalLL.exeTimeMicroseconds, 2) + " us") << "\n";

    cout << left << setw(38) << " Total Execution Time (ms)"
        << left << setw(36) << (formatDouble(totalLL.exeTimeMilliseconds, 4) + " ms") << "\n";

    cout << left << setw(38) << " Total Memory Footprint"
        << left << setw(36) << (to_string(totalLL.memoryFootprintBytes) + " Bytes") << "\n";

    cout << left << setw(38) << " Total Pointer Overhead"
        << left << setw(36) << (to_string(totalLL.pointerOverheadBytes) + " Bytes (Node* next)") << "\n";

    cout << left << setw(38) << " Cache Locality"
        << left << setw(36) << "Lower (Heap Pointer Traversal)" << "\n";

    cout << "============================================================================================================\n";
}

// Functions to run individual sorting algorithms without printing its own performance table
// Pass showRecords=true to display the sorted patient records table for that facility
inline void runBubbleSortMetricsOnly(
    const SinglyLinkedList& sourceLL, const string& facilityName, SortCriterion criterion, SortOrder order, SortPerformanceMetrics& outLLMetrics, bool showRecords = false, int recordLimit = 15
) {
    SinglyLinkedList llCopy = sourceLL;
    bubbleSortLinkedList(llCopy, criterion, order, facilityName, outLLMetrics);
    if (showRecords) {
        displaySortedPatients(llCopy,
            facilityName + " (" + getCriterionLabel(criterion) + ")",
            recordLimit);
    }
}

inline void runQuickSortMetricsOnly(
    const SinglyLinkedList& sourceLL, const string& facilityName, SortCriterion criterion, SortOrder order, SortPerformanceMetrics& outLLMetrics, bool showRecords = false, int recordLimit = 15
) {
    SinglyLinkedList llCopy = sourceLL;
    quickSortLinkedList(llCopy, criterion, order, facilityName, outLLMetrics);
    if (showRecords) {
        displaySortedPatients(llCopy,
            facilityName + " (" + getCriterionLabel(criterion) + ")",
            recordLimit);
    }
}

inline void runMergeSortMetricsOnly(
    const SinglyLinkedList& sourceLL, const string& facilityName, SortCriterion criterion, SortOrder order, SortPerformanceMetrics& outLLMetrics, bool showRecords = false, int recordLimit = 15
) {
    SinglyLinkedList llCopy = sourceLL;
    mergeSortLinkedList(llCopy, criterion, order, facilityName, outLLMetrics);
    if (showRecords) {
        displaySortedPatients(llCopy,
            facilityName + " (" + getCriterionLabel(criterion) + ")",
            recordLimit);
    }
}

// Functions that facilitate in sorting all 3 facilities with one algorithm, then display the grand total performance table
inline void runBubbleSortAllFacilities(
    const SinglyLinkedList& facA_LL, const SinglyLinkedList& facB_LL, const SinglyLinkedList& facC_LL,
    SortCriterion criterion, SortOrder order = ASCENDING, int recordLimit = 15
) {
    SortPerformanceMetrics totalLL;

    cout << "\n>>> SORTING FACILITY A <<<\n";
    SortPerformanceMetrics aLL;
    runBubbleSortMetricsOnly(facA_LL, "Facility A", criterion, order, aLL, true, recordLimit);
    accumulateMetrics(totalLL, aLL, true);

    cout << "\n>>> SORTING FACILITY B <<<\n";
    SortPerformanceMetrics bLL;
    runBubbleSortMetricsOnly(facB_LL, "Facility B", criterion, order, bLL, true, recordLimit);
    accumulateMetrics(totalLL, bLL, false);

    cout << "\n>>> SORTING FACILITY C <<<\n";
    SortPerformanceMetrics cLL;
    runBubbleSortMetricsOnly(facC_LL, "Facility C", criterion, order, cLL, true, recordLimit);
    accumulateMetrics(totalLL, cLL, false);

    displayGrandTotalTable(totalLL);
}

inline void runQuickSortAllFacilities(
    const SinglyLinkedList& facA_LL, const SinglyLinkedList& facB_LL, const SinglyLinkedList& facC_LL, SortCriterion criterion, SortOrder order = ASCENDING, int recordLimit = 15
) {
    SortPerformanceMetrics totalArr, totalLL;

    cout << "\n>>> SORTING FACILITY A <<<\n";
    SortPerformanceMetrics aLL;
    runQuickSortMetricsOnly(facA_LL, "Facility A", criterion, order, aLL, true, recordLimit);
    accumulateMetrics(totalLL, aLL, true);

    cout << "\n>>> SORTING FACILITY B <<<\n";
    SortPerformanceMetrics bLL;
    runQuickSortMetricsOnly(facB_LL, "Facility B", criterion, order, bLL, true, recordLimit);
    accumulateMetrics(totalLL, bLL, false);

    cout << "\n>>> SORTING FACILITY C <<<\n";
    SortPerformanceMetrics cLL;
    runQuickSortMetricsOnly(facC_LL, "Facility C", criterion, order, cLL, true, recordLimit);
    accumulateMetrics(totalLL, cLL, false);

    displayGrandTotalTable(totalLL);
}

inline void runMergeSortAllFacilities(
    const SinglyLinkedList& facA_LL, const SinglyLinkedList& facB_LL, const SinglyLinkedList& facC_LL,SortCriterion criterion, SortOrder order = ASCENDING, int recordLimit = 15
) {
    SortPerformanceMetrics totalArr, totalLL;

    cout << "\n>>> SORTING FACILITY A <<<\n";
    SortPerformanceMetrics aLL;
    runMergeSortMetricsOnly(facA_LL, "Facility A", criterion, order, aLL, true, recordLimit);
    accumulateMetrics(totalLL, aLL, true);

    cout << "\n>>> SORTING FACILITY B <<<\n";
    SortPerformanceMetrics bLL;
    runMergeSortMetricsOnly(facB_LL, "Facility B", criterion, order, bLL, true, recordLimit);
    accumulateMetrics(totalLL, bLL, false);

    cout << "\n>>> SORTING FACILITY C <<<\n";
    SortPerformanceMetrics cLL;
    runMergeSortMetricsOnly(facC_LL, "Facility C", criterion, order, cLL, true, recordLimit);
    accumulateMetrics(totalLL, cLL, false);

    displayGrandTotalTable(totalLL);
}

#endif
