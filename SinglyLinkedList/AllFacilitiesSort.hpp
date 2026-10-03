#ifndef ALL_FACILITIES_SORT_HPP
#define ALL_FACILITIES_SORT_HPP

#include "SortUtils.hpp"
#include "BubbleSort.hpp"
#include "QuickSort.hpp"
#include "MergeSort.hpp"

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
        total.datasetName = "Facility A + Facility B + Facility C (All 3 Facilities)";
        total.criterionName = single.criterionName;
        total.orderName = single.orderName;
        total.timeComplexityBest = single.timeComplexityBest;
        total.timeComplexityAvg = single.timeComplexityAvg;
        total.timeComplexityWorst = single.timeComplexityWorst;
        total.spaceComplexity = single.spaceComplexity;
        total.accessComplexity = single.accessComplexity;
    }
}

inline void displayGrandTotalTable(const SortPerformanceMetrics& totalLL) {
    cout << "\n==============================================================================================================\n";
    cout << "                 GRAND TOTAL SORTING PERFORMANCE SUMMARY (ALL 3 FACILITIES COMBINED)\n";
    cout << "================================================================================================================\n";
    cout << left << setw(28) << "Algorithm" << ": " << totalLL.algorithmName << "\n";
    cout << left << setw(28) << "Facilities Sorted" << ": Facility A + Facility B + Facility C\n";
    cout << left << setw(28) << "Sort Criterion" << ": " << totalLL.criterionName << "\n";
    cout << left << setw(28) << "Order" << ": " << totalLL.orderName << "\n";
    cout << left << setw(28) << "Combined Records" << ": " << totalLL.recordCount << " (Singly Linked List)\n";
    cout << left << setw(28) << "Total Comparisons" << ": " << totalLL.comparisons << "\n";
    cout << left << setw(28) << "Total Swaps / Movements" << ": " << totalLL.swaps << "\n";
    cout << left << setw(28) << "Total Execution Time (us)" << ": " << fixed << setprecision(2) << totalLL.exeTimeMicroseconds << "\n";
    cout << left << setw(28) << "Total Execution Time (ms)" << ": " << fixed << setprecision(4) << totalLL.exeTimeMilliseconds << "\n";
    cout << left << setw(28) << "Total Memory Footprint" << ": " << totalLL.memoryFootprintBytes << " Bytes\n";
    cout << left << setw(28) << "Total Pointer Overhead" << ": " << totalLL.pointerOverheadBytes << " Bytes\n";
    cout << left << setw(28) << "Best Time Complexity" << ": " << totalLL.timeComplexityBest << "\n";
    cout << left << setw(28) << "Average Time Complexity" << ": " << totalLL.timeComplexityAvg << "\n";
    cout << left << setw(28) << "Worst Time Complexity" << ": " << totalLL.timeComplexityWorst << "\n";
    cout << left << setw(28) << "Space Complexity" << ": " << totalLL.spaceComplexity << "\n";
    cout << left << setw(28) << "Access Pattern" << ": " << totalLL.accessComplexity << "\n";
    cout << "================================================================================================================\n";
}

inline void displayGrandSortingComparisonTable(
    const SortPerformanceMetrics& bubble,
    const SortPerformanceMetrics& quick,
    const SortPerformanceMetrics& merge
) {
    cout << "\n==============================================================================================================\n";
    cout << "                 GRAND PERFORMANCE COMPARISON - ALL 3 FACILITIES COMBINED (LINKED LIST)\n";
    cout << "================================================================================================================\n";
    cout << " Criterion : " << left << setw(30) << bubble.criterionName
         << " | Order: " << left << setw(16) << bubble.orderName
         << " | Facilities: Facility A + B + C\n";
    cout << "--------------------------------------------------------------------------------------------------------------\n";;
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
    cout << "==============================================================================================================================\n";
}

inline void runBubbleSortMetricsOnly(
    const SinglyLinkedList& sourceLL,
    const string& facilityName,
    SortCriterion criterion,
    SortOrder order,
    SortPerformanceMetrics& outLLMetrics,
    bool showRecords = false,
    int recordLimit = 15
) {
    SinglyLinkedList llCopy = sourceLL;
    bubbleSortLinkedList(llCopy, criterion, order, facilityName, outLLMetrics);
    if (showRecords) {
        displaySortedPatients(llCopy,
            "Bubble Sort - " + facilityName + " (" + getCriterionLabel(criterion) + ")",
            recordLimit);
    }
}

inline void runQuickSortMetricsOnly(
    const SinglyLinkedList& sourceLL,
    const string& facilityName,
    SortCriterion criterion,
    SortOrder order,
    SortPerformanceMetrics& outLLMetrics,
    bool showRecords = false,
    int recordLimit = 15
) {
    SinglyLinkedList llCopy = sourceLL;
    quickSortLinkedList(llCopy, criterion, order, facilityName, outLLMetrics);
    if (showRecords) {
        displaySortedPatients(llCopy,
            "Quick Sort - " + facilityName + " (" + getCriterionLabel(criterion) + ")",
            recordLimit);
    }
}

inline void runMergeSortMetricsOnly(
    const SinglyLinkedList& sourceLL,
    const string& facilityName,
    SortCriterion criterion,
    SortOrder order,
    SortPerformanceMetrics& outLLMetrics,
    bool showRecords = false,
    int recordLimit = 15
) {
    SinglyLinkedList llCopy = sourceLL;
    mergeSortLinkedList(llCopy, criterion, order, facilityName, outLLMetrics);
    if (showRecords) {
        displaySortedPatients(llCopy,
            "Merge Sort - " + facilityName + " (" + getCriterionLabel(criterion) + ")",
            recordLimit);
    }
}

inline void runBubbleSortAllFacilities(
    const SinglyLinkedList& facA_LL,
    const SinglyLinkedList& facB_LL,
    const SinglyLinkedList& facC_LL,
    SortCriterion criterion,
    SortOrder order = ASCENDING,
    int recordLimit = 15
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
    const SinglyLinkedList& facA_LL,
    const SinglyLinkedList& facB_LL,
    const SinglyLinkedList& facC_LL,
    SortCriterion criterion, 
    SortOrder order = ASCENDING,
    int recordLimit = 15
) {
    SortPerformanceMetrics totalLL;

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
    const SinglyLinkedList& facA_LL,
    const SinglyLinkedList& facB_LL,
    const SinglyLinkedList& facC_LL,
    SortCriterion criterion,
    SortOrder order = ASCENDING,
    int recordLimit = 15
) {
    SortPerformanceMetrics totalLL;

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

inline void runAllAlgorithmsExperiment(
    const SinglyLinkedList& sourceList,
    const string& facilityName,
    SortCriterion criterion,
    SortOrder order = ASCENDING,
    int recordLimit = 15
) {
    // 1. Run bubble sort
    SinglyLinkedList bubbleCopy = sourceList;
    SortPerformanceMetrics bubbleMetrics;
    bubbleSortLinkedList(bubbleCopy, criterion, order, facilityName, bubbleMetrics);

    // 2. Run quick sort
    SinglyLinkedList quickCopy = sourceList;
    SortPerformanceMetrics quickMetrics;
    quickSortLinkedList(quickCopy, criterion, order, facilityName, quickMetrics);

    // 3. Run merge sort
    SinglyLinkedList mergeCopy = sourceList;
    SortPerformanceMetrics mergeMetrics;
    mergeSortLinkedList(mergeCopy, criterion, order, facilityName, mergeMetrics);

    displaySortedPatients(bubbleCopy, "Bubble Sort - " + facilityName + " (" + getCriterionLabel(criterion) + ")", recordLimit);
    displaySortedPatients(quickCopy, "Quick Sort - " + facilityName + " (" + getCriterionLabel(criterion) + ")", recordLimit);
    displaySortedPatients(mergeCopy, "Merge Sort - " + facilityName + " (" + getCriterionLabel(criterion) + ")", recordLimit);

    displaySortingComparisonTable(bubbleMetrics, quickMetrics, mergeMetrics);
}

inline void runAllAlgorithmsAllFacilities(
    const SinglyLinkedList& facA_LL,
    const SinglyLinkedList& facB_LL,
    const SinglyLinkedList& facC_LL,
    SortCriterion criterion,
    SortOrder order = ASCENDING
) {
    SortPerformanceMetrics totalBubble;
    SortPerformanceMetrics totalQuick;
    SortPerformanceMetrics totalMerge;

    // Bubble sort on all 3 facilities
    SortPerformanceMetrics bA, bB, bC;
    runBubbleSortMetricsOnly(facA_LL, "Facility A", criterion, order, bA, false);
    accumulateMetrics(totalBubble, bA, true);
    runBubbleSortMetricsOnly(facB_LL, "Facility B", criterion, order, bB, false);
    accumulateMetrics(totalBubble, bB, false);
    runBubbleSortMetricsOnly(facC_LL, "Facility C", criterion, order, bC, false);
    accumulateMetrics(totalBubble, bC, false);

    // Quick sort on all 3 facilities
    SortPerformanceMetrics qA, qB, qC;
    runQuickSortMetricsOnly(facA_LL, "Facility A", criterion, order, qA, false);
    accumulateMetrics(totalQuick, qA, true);
    runQuickSortMetricsOnly(facB_LL, "Facility B", criterion, order, qB, false);
    accumulateMetrics(totalQuick, qB, false);
    runQuickSortMetricsOnly(facC_LL, "Facility C", criterion, order, qC, false);
    accumulateMetrics(totalQuick, qC, false);

    // Merge sort on all 3 facilities
    SortPerformanceMetrics mA, mB, mC;
    runMergeSortMetricsOnly(facA_LL, "Facility A", criterion, order, mA, false);
    accumulateMetrics(totalMerge, mA, true);
    runMergeSortMetricsOnly(facB_LL, "Facility B", criterion, order, mB, false);
    accumulateMetrics(totalMerge, mB, false);
    runMergeSortMetricsOnly(facC_LL, "Facility C", criterion, order, mC, false);
    accumulateMetrics(totalMerge, mC, false);

    displayGrandSortingComparisonTable(totalBubble, totalQuick, totalMerge);
}

#endif
