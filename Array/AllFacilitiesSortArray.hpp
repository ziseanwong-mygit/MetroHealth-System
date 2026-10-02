#ifndef ALL_FACILITIES_SORT_ARRAY_HPP
#define ALL_FACILITIES_SORT_ARRAY_HPP

#include "BubbleSortArray.hpp"
#include "QuickSortArray.hpp"
#include "MergeSortArray.hpp"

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
inline void displayGrandTotalTable(const SortPerformanceMetrics& totalArr) {
    cout << "\n============================================================================================================\n";
    cout << "               GRAND TOTAL SORTING PERFORMANCE BENCHMARK (ALL 3 FACILITIES COMBINED)\n";
    cout << "============================================================================================================\n";
    cout << " Criterion: " << left << setw(32) << totalArr.criterionName
        << " | Order: " << totalArr.orderName << "\n";
    cout << " Facilities Sorted : Facility A + Facility B + Facility C\n";
    cout << " Combined Records  : " << totalArr.recordCount << " (Array) | " << "\n";
    cout << "------------------------------------------------------------------------------------------------------------\n";
    cout << left << setw(38) << " Metric / Attribute" << "\n";
    cout << "------------------------------------------------------------------------------------------------------------\n";

    cout << left << setw(38) << " Algorithm Used"
        << left << setw(36) << totalArr.algorithmName << "\n";

    cout << left << setw(38) << " Total Records Sorted"
        << left << setw(36) << totalArr.recordCount << "\n";

    cout << "------------------------------------------------------------------------------------------------------------\n";
    cout << " [Theoretical Time & Space Complexity]\n";
    cout << "------------------------------------------------------------------------------------------------------------\n";

    cout << left << setw(38) << " Best-Case Time Complexity"
        << left << setw(36) << totalArr.timeComplexityBest << "\n";

    cout << left << setw(38) << " Average-Case Time Complexity"
        << left << setw(36) << totalArr.timeComplexityAvg << "\n";

    cout << left << setw(38) << " Worst-Case Time Complexity"
        << left << setw(36) << totalArr.timeComplexityWorst << "\n";

    cout << left << setw(38) << " Auxiliary Space Complexity"
        << left << setw(36) << totalArr.spaceComplexity << "\n";

    cout << left << setw(38) << " Element Access / Traversal"
        << left << setw(36) << totalArr.accessComplexity << "\n";

    cout << "------------------------------------------------------------------------------------------------------------\n";
    cout << " [Combined Empirical Benchmark (Facility A + B + C)]\n";
    cout << "------------------------------------------------------------------------------------------------------------\n";

    cout << left << setw(38) << " Total Comparisons Made"
        << left << setw(36) << totalArr.comparisons << "\n";

    cout << left << setw(38) << " Total Swaps / Data Moves"
        << left << setw(36) << totalArr.swaps << "\n";

    cout << left << setw(38) << " Total Execution Time (us)"
        << left << setw(36) << (formatDouble(totalArr.exeTimeMicroseconds, 2) + " us") << "\n";

    cout << left << setw(38) << " Total Execution Time (ms)"
        << left << setw(36) << (formatDouble(totalArr.exeTimeMilliseconds, 4) + " ms") << "\n";

    cout << left << setw(38) << " Total Memory Footprint"
        << left << setw(36) << (to_string(totalArr.memoryFootprintBytes) + " Bytes") << "\n";

    cout << left << setw(38) << " Total Pointer Overhead"
        << left << setw(36) << "0 Bytes (Contiguous Array)" << "\n";

    cout << left << setw(38) << " Cache Locality"
        << left << setw(36) << "High (Contiguous RAM)" << "\n";

    cout << "============================================================================================================\n";
}

// Functions to run individual sorting algorithms without printing its own performance table
// Pass showRecords=true to display the sorted patient records table for that facility
inline void runBubbleSortMetricsOnly(
    const DynamicArray& sourceArr, const string& facilityName, SortCriterion criterion, SortOrder order,
    SortPerformanceMetrics& outArrMetrics, bool showRecords = false, 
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
    const DynamicArray& sourceArr, const string& facilityName, SortCriterion criterion, SortOrder order, SortPerformanceMetrics& outArrMetrics, bool showRecords = false,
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
    const DynamicArray& sourceArr, const string& facilityName, SortCriterion criterion, SortOrder order, SortPerformanceMetrics& outArrMetrics, bool showRecords = false,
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

// Functions that facilitate in sorting all 3 facilities with one algorithm, then display the grand total performance table
inline void runBubbleSortAllFacilities(
    const DynamicArray& facA_Arr, const DynamicArray& facB_Arr, const DynamicArray& facC_Arr, SortCriterion criterion, SortOrder order = ASCENDING, int recordLimit = 15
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
    const DynamicArray& facA_Arr, const DynamicArray& facB_Arr, const DynamicArray& facC_Arr, SortCriterion criterion, SortOrder order = ASCENDING, int recordLimit = 15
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
    const DynamicArray& facA_Arr, const DynamicArray& facB_Arr, const DynamicArray& facC_Arr, SortCriterion criterion, SortOrder order = ASCENDING, int recordLimit = 15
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

#endif
