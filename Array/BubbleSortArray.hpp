#ifndef BUBBLE_SORT_ARRAY_HPP
#define BUBBLE_SORT_ARRAY_HPP

#include "SortUtilsArray.hpp"

// ---------------------------Bubble Sort Algorithm (Dynamic Array)---------------------------

inline void bubbleSortArray(
    DynamicArray& arr, SortCriterion criterion, SortOrder order, const string& datasetName, SortPerformanceMetrics& metrics
) {
    int n = arr.getSize();

    metrics.algorithmName = "Bubble Sort";
    metrics.datasetName = datasetName;
    metrics.criterionName = getCriterionLabel(criterion);
    metrics.orderName = getOrderLabel(order);
    metrics.recordCount = n;
    metrics.comparisons = 0;
    metrics.swaps = 0;
    metrics.pointerOverheadBytes = 0;
    // Memory footprint = sizeof(DynamicArray class) + capacity * sizeof(Patient)
    metrics.memoryFootprintBytes = sizeof(DynamicArray) + (size_t)arr.getCapacity() * sizeof(Patient);

    metrics.timeComplexityBest = "O(N) - Linear (Early Break)";
    metrics.timeComplexityAvg = "O(N^2) - Quadratic";
    metrics.timeComplexityWorst = "O(N^2) - Quadratic (Reversed)";
    metrics.spaceComplexity = "O(1) - In-place Array";
    metrics.accessComplexity = "O(1) Direct Indexing [j]";

    // Edge case: If the array has 0 or 1 element, it's already sorted
    if (n <= 1) {
        metrics.exeTimeMicroseconds = 0.0;
        metrics.exeTimeMilliseconds = 0.0;
        return;
    }

    auto startTime = chrono::high_resolution_clock::now();

    // Bubble sort with early-termination flag
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            metrics.comparisons++;
            if (shouldSwapPatients(arr[j], arr[j + 1], criterion, order)) {
                arr.swapElements(j, j + 1);
                metrics.swaps++;
                swapped = true;
            }
        }
        // If no two elements were swapped in the inner loop, array is already sorted
        if (!swapped) {
            break;
        }
    }

    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> elapsedMicros = endTime - startTime;
    // Record execution time in microseconds and milliseconds
    metrics.exeTimeMicroseconds = elapsedMicros.count();
    metrics.exeTimeMilliseconds = metrics.exeTimeMicroseconds / 1000.0;
}

// Function used by main.cpp to begin the sorting process and display results.
inline void runSortingExperiment(
    const DynamicArray& sourceArr, const string& facilityName, SortCriterion criterion, SortOrder order = ASCENDING, bool showRecords = true, int recordLimit = 15
) {
    // Work on deep copies so the original datasets remain intact for other operations
    DynamicArray arrCopy = sourceArr;

    SortPerformanceMetrics arrMetrics;

    bubbleSortArray(arrCopy, criterion, order, facilityName, arrMetrics);

    if (showRecords) {
        displaySortedPatients(arrCopy, facilityName + " (" + getCriterionLabel(criterion) + ")", recordLimit);
    }

    displaySortingComparisonTable(arrMetrics);
}

#endif
