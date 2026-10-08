#ifndef BUBBLE_SORT_HPP
#define BUBBLE_SORT_HPP

#include "SortUtils.hpp"

inline void bubbleSortArray(
    DynamicArray& arr,
    SortCriterion criterion,
    SortOrder order,
    const string& datasetName,
    SortPerformanceMetrics& metrics
) {
    int n = arr.getSize();
    metrics.algorithmName = "Bubble Sort (Dynamic Array)";
    metrics.datasetName = datasetName;
    metrics.criterionName = getCriterionLabel(criterion);
    metrics.orderName = getOrderLabel(order);
    metrics.recordCount = n;
    metrics.comparisons = 0;
    metrics.swaps = 0;
    metrics.pointerOverheadBytes = 0;
    metrics.memoryFootprintBytes = sizeof(DynamicArray) + (size_t)arr.getCapacity() * sizeof(Patient);
    metrics.timeComplexityBest = "O(N) - Linear (Early Break)";
    metrics.timeComplexityAvg = "O(N^2) - Quadratic";
    metrics.timeComplexityWorst = "O(N^2) - Quadratic (Reversed)";
    metrics.spaceComplexity = "O(1) - In-place Array";
    metrics.accessComplexity = "O(1) Direct Indexing [j]";

    if (n <= 1) {
        metrics.exeTimeMicroseconds = 0.0;
        metrics.exeTimeMilliseconds = 0.0;
        return;
    }

    auto startTime = chrono::high_resolution_clock::now();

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

inline void runBubbleSortExperiment(
    const DynamicArray& sourceArr,
    const string& facilityName,
    SortCriterion criterion,
    SortOrder order = ASCENDING,
    bool showRecords = true,
    int recordLimit = 15
) {
    DynamicArray arrCopy = sourceArr;
    SortPerformanceMetrics metrics;
    bubbleSortArray(arrCopy, criterion, order, facilityName, metrics);
    if (showRecords) {
        displaySortedPatients(arrCopy, facilityName + " (" + getCriterionLabel(criterion) + ")", recordLimit);
    }
    displaySortingPerformance(metrics);
}

#endif
