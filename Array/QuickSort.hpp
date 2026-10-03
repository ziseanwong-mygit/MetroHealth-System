#ifndef QUICK_SORT_HPP
#define QUICK_SORT_HPP

#include "SortUtils.hpp"

inline int partitionArray(
    DynamicArray& arr,
    int low,
    int high,
    SortCriterion criterion,
    SortOrder order,
    long long& comparisons,
    long long& swaps
) {
    Patient pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        comparisons++;
        if (comesBefore(arr[j], pivot, criterion, order)) {
            i++;
            arr.swapElements(i, j);
            swaps++;
        }
    }
    arr.swapElements(i + 1, high);
    swaps++;
    return i + 1;
}

inline void quickSortArrayHelper(
    DynamicArray& arr, int low, int high, SortCriterion criterion, SortOrder order, long long& comparisons, long long& swaps
) {
    if (low < high) {
        int pivotIndex = partitionArray(arr, low, high, criterion, order, comparisons, swaps);
        quickSortArrayHelper(arr, low, pivotIndex - 1, criterion, order, comparisons, swaps);
        quickSortArrayHelper(arr, pivotIndex + 1, high, criterion, order, comparisons, swaps);
    }
}

inline void quickSortArray(
    DynamicArray& arr,
    SortCriterion criterion,
    SortOrder order,
    const string& datasetName,
    SortPerformanceMetrics& metrics
) {
    int n = arr.getSize();

    metrics.algorithmName = "Quick Sort (Dynamic Array)";
    metrics.datasetName = datasetName;
    metrics.criterionName = getCriterionLabel(criterion);
    metrics.orderName = getOrderLabel(order);
    metrics.recordCount = n;
    metrics.comparisons = 0;
    metrics.swaps = 0;
    metrics.pointerOverheadBytes = 0;
    metrics.memoryFootprintBytes = sizeof(DynamicArray) + (size_t)arr.getCapacity() * sizeof(Patient);
    metrics.timeComplexityBest = "O(N log N) - Log-Linear";
    metrics.timeComplexityAvg = "O(N log N) - Log-Linear";
    metrics.timeComplexityWorst = "O(N^2) - Quadratic (Unbalanced)";
    metrics.spaceComplexity = "O(log N) - Call Stack";
    metrics.accessComplexity = "O(1) Direct Indexing [i]";

    if (n <= 1) {
        metrics.exeTimeMicroseconds = 0.0;
        metrics.exeTimeMilliseconds = 0.0;
        return;
    }

    auto startTime = chrono::high_resolution_clock::now();
    quickSortArrayHelper(arr, 0, n - 1, criterion, order, metrics.comparisons, metrics.swaps);
    auto endTime = chrono::high_resolution_clock::now();

    chrono::duration<double, micro> elapsedMicros = endTime - startTime;
    metrics.exeTimeMicroseconds = elapsedMicros.count();
    metrics.exeTimeMilliseconds = metrics.exeTimeMicroseconds / 1000.0;
}

inline void runQuickSortExperiment(
    const DynamicArray& sourceArr,
    const string& facilityName,
    SortCriterion criterion,
    SortOrder order = ASCENDING,
    bool showRecords = true,
    int recordLimit = 15
) {
    DynamicArray arrCopy = sourceArr;
    SortPerformanceMetrics metrics;
    quickSortArray(arrCopy, criterion, order, facilityName, metrics);
    if (showRecords) {
        displaySortedPatients(arrCopy, facilityName + " (" + getCriterionLabel(criterion) + ")", recordLimit);
    }
    displaySortingPerformance(metrics);
}

#endif
