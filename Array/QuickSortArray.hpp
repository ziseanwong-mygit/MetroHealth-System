#ifndef QUICK_SORT_ARRAY_HPP
#define QUICK_SORT_ARRAY_HPP

#include "SortUtilsArray.hpp"

// ---------------------------Quick Sort Algorithm (Dynamic Array)---------------------------

// Internal partition function for dynamic array; return the final sorted index of the pivot
inline int partitionArray(
    DynamicArray& arr, int low, int high, SortCriterion criterion, SortOrder order, long long& comparisons, long long& swaps
) {
    Patient pivot = arr[high]; // The pivot is the last element in the range
    int i = low - 1;           // i tracks the boundary of the "smaller" region

    for (int j = low; j < high; j++) {
        comparisons++;
        // If current element belongs on the left side of the pivot
        if (comesBefore(arr[j], pivot, criterion, order)) {
            i++;
            arr.swapElements(i, j); // Move it into the "smaller" region
            swaps++;
        }
    }
    // Place the pivot in its correct sorted position
    arr.swapElements(i + 1, high);
    swaps++;
    return i + 1; // Return the pivot's final index
}

// The main process to sort dynamic array using quick sort
inline void quickSortArrayHelper(
    DynamicArray& arr, int low, int high, SortCriterion criterion, SortOrder order, long long& comparisons, long long& swaps
) {
    if (low < high) {
        // Partition: put the pivot in its correct place, get its index
        int pivotIndex = partitionArray(arr, low, high, criterion, order, comparisons, swaps);

        // Recursively sort the left part  (elements smaller than pivot)
        quickSortArrayHelper(arr, low, pivotIndex - 1, criterion, order, comparisons, swaps);

        // Recursively sort the right part (elements larger than pivot)
        quickSortArrayHelper(arr, pivotIndex + 1, high, criterion, order, comparisons, swaps);
    }
}

// Recursively sort left or right partitions of the dynamic array
inline void quickSortArray(
    DynamicArray& arr, SortCriterion criterion, SortOrder order, const string& datasetName, SortPerformanceMetrics& metrics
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
    // Memory footprint = sizeof(DynamicArray class) + capacity * sizeof(Patient)
    metrics.memoryFootprintBytes = sizeof(DynamicArray) + (size_t)arr.getCapacity() * sizeof(Patient);

    // Complexity specifications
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

// Function used by main.cpp to begin the sorting process and display results.
inline void runQuickSortExperiment(
    const DynamicArray& sourceArr, const string& facilityName, SortCriterion criterion, SortOrder order = ASCENDING, bool showRecords = true, int recordLimit = 15
) {
    // Deep copies so original datasets remain intact for other operations
    DynamicArray arrCopy = sourceArr;

    SortPerformanceMetrics arrMetrics;

    quickSortArray(arrCopy, criterion, order, facilityName, arrMetrics);

    if (showRecords) {
        displaySortedPatients(arrCopy, facilityName + " (" + getCriterionLabel(criterion) + ")", recordLimit);
    }

    displaySortingComparisonTable(arrMetrics);
}

#endif
