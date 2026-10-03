#ifndef ALL_FACILITIES_SORT_HPP
#define ALL_FACILITIES_SORT_HPP

#include "SortUtils.hpp";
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

inline void displayGrandTotalTable(const SortPerformanceMetrics& totalArr) {
    cout << "\n==============================================================================================================\n";
    cout << "                 GRAND TOTAL SORTING PERFORMANCE SUMMARY (ALL 3 FACILITIES COMBINED)\n";
    cout << "================================================================================================================\n";
    cout << left << setw(28) << "Algorithm" << ": " << totalArr.algorithmName << "\n";
    cout << left << setw(28) << "Facilities Sorted" << ": Facility A + Facility B + Facility C\n";
    cout << left << setw(28) << "Sort Criterion" << ": " << totalArr.criterionName << "\n";
    cout << left << setw(28) << "Order" << ": " << totalArr.orderName << "\n";
    cout << left << setw(28) << "Combined Records" << ": " << totalArr.recordCount << " (Singly Linked List)\n";
    cout << left << setw(28) << "Total Comparisons" << ": " << totalArr.comparisons << "\n";
    cout << left << setw(28) << "Total Swaps / Movements" << ": " << totalArr.swaps << "\n";
    cout << left << setw(28) << "Total Execution Time (us)" << ": " << fixed << setprecision(2) << totalArr.exeTimeMicroseconds << "\n";
    cout << left << setw(28) << "Total Execution Time (ms)" << ": " << fixed << setprecision(4) << totalArr.exeTimeMilliseconds << "\n";
    cout << left << setw(28) << "Total Memory Footprint" << ": " << totalArr.memoryFootprintBytes << " Bytes\n";
    cout << left << setw(28) << "Total Pointer Overhead" << ": " << totalArr.pointerOverheadBytes << " Bytes\n";
    cout << left << setw(28) << "Best Time Complexity" << ": " << totalArr.timeComplexityBest << "\n";
    cout << left << setw(28) << "Average Time Complexity" << ": " << totalArr.timeComplexityAvg << "\n";
    cout << left << setw(28) << "Worst Time Complexity" << ": " << totalArr.timeComplexityWorst << "\n";
    cout << left << setw(28) << "Space Complexity" << ": " << totalArr.spaceComplexity << "\n";
    cout << left << setw(28) << "Access Pattern" << ": " << totalArr.accessComplexity << "\n";
    cout << "================================================================================================================\n";
}

inline void displayGrandSortingComparisonTable(
    const SortPerformanceMetrics& bubble,
    const SortPerformanceMetrics& quick,
    const SortPerformanceMetrics& merge
) {
    cout << "\n==============================================================================================================\n";
    cout << "                 GRAND PERFORMANCE COMPARISON - ALL 3 FACILITIES COMBINED (DYNAMIC ARRAY)\n";
    cout << "==============================================================================================================\n";
    cout << " Criterion : " << left << setw(30) << bubble.criterionName
        << " | Order: " << left << setw(16) << bubble.orderName
        << " | Facilities: Facility A + B + C\n";
    cout << "--------------------------------------------------------------------------------------------------------------\n";
    cout << left << setw(32) << "Algorithm"
        << right << setw(12) << "Records"
        << setw(16) << "Comparisons"
        << setw(12) << "Moves"
        << setw(12) << "Time (us)"
        << setw(12) << "Memory (B)"
        << setw(12) << "Pointer O/H" << "\n";
    cout << "--------------------------------------------------------------------------------------------------------------\n";

    const SortPerformanceMetrics metrics[3] = { bubble, quick, merge };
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

inline void runBubbleSortMetricsOnly(
    const DynamicArray& sourceArr,
    const string& facilityName,
    SortCriterion criterion,
    SortOrder order,
    SortPerformanceMetrics& outArrMetrics,
    bool showRecords = false, 
    int recordLimit = 15
) {
    DynamicArray arrCopy = sourceArr;
    bubbleSortArray(arrCopy, criterion, order, facilityName, outArrMetrics);
    if (showRecords) {
        displaySortedPatients(arrCopy,
            facilityName + " (" + getCriterionLabel(criterion) + ")",
            recordLimit);
    }
}

inline void runQuickSortMetricsOnly(
    const DynamicArray& sourceArr,
    const string& facilityName,
    SortCriterion criterion,
    SortOrder order,
    SortPerformanceMetrics& outArrMetrics,
    bool showRecords = false,
    int recordLimit = 15
) {
    DynamicArray arrCopy = sourceArr;
    quickSortArray(arrCopy, criterion, order, facilityName, outArrMetrics);
    if (showRecords) {
        displaySortedPatients(arrCopy,
            facilityName + " (" + getCriterionLabel(criterion) + ")",
            recordLimit);
    }
}

inline void runMergeSortMetricsOnly(
    const DynamicArray& sourceArr,
    const string& facilityName,
    SortCriterion criterion,
    SortOrder order,
    SortPerformanceMetrics& outArrMetrics,
    bool showRecords = false,
    int recordLimit = 15
) {
    DynamicArray arrCopy = sourceArr;
    mergeSortArray(arrCopy, criterion, order, facilityName, outArrMetrics);
    if (showRecords) {
        displaySortedPatients(arrCopy,
            facilityName + " (" + getCriterionLabel(criterion) + ")",
            recordLimit);
    }
}

inline void runBubbleSortAllFacilities(
    const DynamicArray& facA_Arr,
    const DynamicArray& facB_Arr,
    const DynamicArray& facC_Arr,
    SortCriterion criterion,
    SortOrder order = ASCENDING,
    int recordLimit = 15
) {
    SortPerformanceMetrics totalArr;

    cout << "\n>>> SORTING FACILITY A <<<\n";
    SortPerformanceMetrics aArr;
    runBubbleSortMetricsOnly(facA_Arr, "Facility A", criterion, order, aArr, true, recordLimit);
    accumulateMetrics(totalArr, aArr, true);

    cout << "\n>>> SORTING FACILITY B <<<\n";
    SortPerformanceMetrics bArr;
    runBubbleSortMetricsOnly(facB_Arr, "Facility B", criterion, order, bArr, true, recordLimit);
    accumulateMetrics(totalArr, bArr, false);

    cout << "\n>>> SORTING FACILITY C <<<\n";
    SortPerformanceMetrics cArr;
    runBubbleSortMetricsOnly(facC_Arr, "Facility C", criterion, order, cArr, true, recordLimit);
    accumulateMetrics(totalArr, cArr, false);

    displayGrandTotalTable(totalArr);
}

inline void runQuickSortAllFacilities(
    const DynamicArray& facA_Arr,
    const DynamicArray& facB_Arr,
    const DynamicArray& facC_Arr,
    SortCriterion criterion,
    SortOrder order = ASCENDING,
    int recordLimit = 15
) {
    SortPerformanceMetrics totalArr;

    cout << "\n>>> SORTING FACILITY A <<<\n";
    SortPerformanceMetrics aArr;
    runQuickSortMetricsOnly(facA_Arr, "Facility A", criterion, order, aArr, true, recordLimit);
    accumulateMetrics(totalArr, aArr, true);

    cout << "\n>>> SORTING FACILITY B <<<\n";
    SortPerformanceMetrics bArr;
    runQuickSortMetricsOnly(facB_Arr, "Facility B", criterion, order, bArr, true, recordLimit);
    accumulateMetrics(totalArr, bArr, false);

    cout << "\n>>> SORTING FACILITY C <<<\n";
    SortPerformanceMetrics cArr;
    runQuickSortMetricsOnly(facC_Arr, "Facility C", criterion, order, cArr, true, recordLimit);
    accumulateMetrics(totalArr, cArr, false);

    displayGrandTotalTable(totalArr);
}

inline void runMergeSortAllFacilities(
    const DynamicArray& facA_Arr,
    const DynamicArray& facB_Arr,
    const DynamicArray& facC_Arr,
    SortCriterion criterion,
    SortOrder order = ASCENDING,
    int recordLimit = 15
) {
    SortPerformanceMetrics totalArr;

    cout << "\n>>> SORTING FACILITY A <<<\n";
    SortPerformanceMetrics aArr;
    runMergeSortMetricsOnly(facA_Arr, "Facility A", criterion, order, aArr, true, recordLimit);
    accumulateMetrics(totalArr, aArr, true);

    cout << "\n>>> SORTING FACILITY B <<<\n";
    SortPerformanceMetrics bArr;
    runMergeSortMetricsOnly(facB_Arr, "Facility B", criterion, order, bArr, true, recordLimit);
    accumulateMetrics(totalArr, bArr, false);

    cout << "\n>>> SORTING FACILITY C <<<\n";
    SortPerformanceMetrics cArr;
    runMergeSortMetricsOnly(facC_Arr, "Facility C", criterion, order, cArr, true, recordLimit);
    accumulateMetrics(totalArr, cArr, false);

    displayGrandTotalTable(totalArr);
}

inline void runAllAlgorithmsExperiment(
    const DynamicArray& sourceList,
    const string& facilityName,
    SortCriterion criterion,
    SortOrder order = ASCENDING,
    int recordLimit = 15
) {
    // 1. Run bubble sort
    DynamicArray bubbleCopy = sourceList;
    SortPerformanceMetrics bubbleMetrics;
    bubbleSortArray(bubbleCopy, criterion, order, facilityName, bubbleMetrics);

    // 2. Run quick sort
    DynamicArray quickCopy = sourceList;
    SortPerformanceMetrics quickMetrics;
    quickSortArray(quickCopy, criterion, order, facilityName, quickMetrics);

    // 3. Run merge sort
    DynamicArray mergeCopy = sourceList;
    SortPerformanceMetrics mergeMetrics;
    mergeSortArray(mergeCopy, criterion, order, facilityName, mergeMetrics);

    displaySortedPatients(bubbleCopy, "Bubble Sort - " + facilityName + " (" + getCriterionLabel(criterion) + ")", recordLimit);
    displaySortedPatients(quickCopy, "Quick Sort - " + facilityName + " (" + getCriterionLabel(criterion) + ")", recordLimit);
    displaySortedPatients(mergeCopy, "Merge Sort - " + facilityName + " (" + getCriterionLabel(criterion) + ")", recordLimit);

    displaySortingComparisonTable(bubbleMetrics, quickMetrics, mergeMetrics);
}

inline void runAllAlgorithmsAllFacilities(
    const DynamicArray& facA_arr,
    const DynamicArray& facB_arr,
    const DynamicArray& facC_arr,
    SortCriterion criterion,
    SortOrder order = ASCENDING
) {
    SortPerformanceMetrics totalBubble;
    SortPerformanceMetrics totalQuick;
    SortPerformanceMetrics totalMerge;

    // Bubble sort on all 3 facilities
    SortPerformanceMetrics bA, bB, bC;
    runBubbleSortMetricsOnly(facA_arr, "Facility A", criterion, order, bA, false);
    accumulateMetrics(totalBubble, bA, true);
    runBubbleSortMetricsOnly(facB_arr, "Facility B", criterion, order, bB, false);
    accumulateMetrics(totalBubble, bB, false);
    runBubbleSortMetricsOnly(facC_arr, "Facility C", criterion, order, bC, false);
    accumulateMetrics(totalBubble, bC, false);

    // Quick sort on all 3 facilities
    SortPerformanceMetrics qA, qB, qC;
    runQuickSortMetricsOnly(facA_arr, "Facility A", criterion, order, qA, false);
    accumulateMetrics(totalQuick, qA, true);
    runQuickSortMetricsOnly(facB_arr, "Facility B", criterion, order, qB, false);
    accumulateMetrics(totalQuick, qB, false);
    runQuickSortMetricsOnly(facC_arr, "Facility C", criterion, order, qC, false);
    accumulateMetrics(totalQuick, qC, false);

    // Merge sort on all 3 facilities
    SortPerformanceMetrics mA, mB, mC;
    runMergeSortMetricsOnly(facA_arr, "Facility A", criterion, order, mA, false);
    accumulateMetrics(totalMerge, mA, true);
    runMergeSortMetricsOnly(facB_arr, "Facility B", criterion, order, mB, false);
    accumulateMetrics(totalMerge, mB, false);
    runMergeSortMetricsOnly(facC_arr, "Facility C", criterion, order, mC, false);
    accumulateMetrics(totalMerge, mC, false);

    displayGrandSortingComparisonTable(totalBubble, totalQuick, totalMerge);
}

#endif
