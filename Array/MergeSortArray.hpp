#ifndef MERGE_SORT_ARRAY_HPP
#define MERGE_SORT_ARRAY_HPP

#include "SortUtilsArray.hpp"

// ---------------------------Merge Sort Algorithm (Dynamic Array)---------------------------

// Internal merge step for dynamic array
inline void mergeArray(
    DynamicArray& arr, int low, int mid, int high, SortCriterion criterion, SortOrder order, long long& comparisons, long long& swaps
) {

    int leftSize = mid - low + 1;
    int rightSize = high - mid;

    Patient* leftBuf = new Patient[leftSize];
    Patient* rightBuf = new Patient[rightSize];

    for (int i = 0; i < leftSize; i++) leftBuf[i] = arr[low + i];
    for (int j = 0; j < rightSize; j++) rightBuf[j] = arr[mid + 1 + j];

    int i = 0; // Pointer into leftBuf
    int j = 0; // Pointer into rightBuf
    int k = low;

    while (i < leftSize && j < rightSize) {
        comparisons++;
        if (comesBefore(leftBuf[i], rightBuf[j], criterion, order)) {
            arr[k] = leftBuf[i];
            i++;
        }
        else {
            arr[k] = rightBuf[j];
            j++;
            swaps++;
        }
        k++;
    }

    while (i < leftSize) {
        arr[k] = leftBuf[i];
        i++; k++;
    }

    while (j < rightSize) {
        arr[k] = rightBuf[j];
        j++; k++;
    }

    delete[] leftBuf;
    delete[] rightBuf;
}

// The main process to sort dynamic array using merge sort
inline void mergeSortArrayHelper(
    DynamicArray& arr, int low, int high, SortCriterion criterion, SortOrder order, long long& comparisons, long long& swaps
) {
    // Base case: a single element is already sorted
    if (low >= high) {
        return; 
    }

    int mid = low + (high - low) / 2; // Find the midpoint (avoids integer overflow)

    // Recursively sort the left half
    mergeSortArrayHelper(arr, low, mid, criterion, order, comparisons, swaps);

    // Recursively sort the right half
    mergeSortArrayHelper(arr, mid + 1, high, criterion, order, comparisons, swaps);

    // Merge the two sorted halves back together
    mergeArray(arr, low, mid, high, criterion, order, comparisons, swaps);
}

// Recursively sort left or right partitions of the dynamic array
inline void mergeSortArray(
    DynamicArray& arr, SortCriterion criterion, SortOrder order, const string& datasetName, SortPerformanceMetrics& metrics
) {
    int n = arr.getSize();

    metrics.algorithmName = "Merge Sort (Dynamic Array)";
    metrics.datasetName = datasetName;
    metrics.criterionName = getCriterionLabel(criterion);
    metrics.orderName = getOrderLabel(order);
    metrics.recordCount = n;
    metrics.comparisons = 0;
    metrics.swaps = 0;
    metrics.pointerOverheadBytes = 0;
    // Memory footprint = container memory + O(N) temporary merge buffer
    metrics.memoryFootprintBytes = sizeof(DynamicArray) + (size_t)arr.getCapacity() * sizeof(Patient)
        + (size_t)n * sizeof(Patient);

    metrics.timeComplexityBest = "O(N log N) - Log-Linear";
    metrics.timeComplexityAvg = "O(N log N) - Log-Linear";
    metrics.timeComplexityWorst = "O(N log N) - Guaranteed";
    metrics.spaceComplexity = "O(N) - Aux Merge Buffers";
    metrics.accessComplexity = "O(1) Midpoint / Index";

    if (n <= 1) {
        metrics.exeTimeMicroseconds = 0.0;
        metrics.exeTimeMilliseconds = 0.0;
        return;
    }

    auto startTime = chrono::high_resolution_clock::now();

    mergeSortArrayHelper(arr, 0, n - 1, criterion, order, metrics.comparisons, metrics.swaps);

    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> elapsedMicros = endTime - startTime;
    metrics.exeTimeMicroseconds = elapsedMicros.count();
    metrics.exeTimeMilliseconds = metrics.exeTimeMicroseconds / 1000.0;
}

// Function used by main.cpp to begin the sorting process and display results.
inline void runMergeSortExperiment(
    const DynamicArray& sourceArr, const string& facilityName, SortCriterion criterion, SortOrder order = ASCENDING, bool showRecords = true, int recordLimit = 15
) {
    // Deep copies so original datasets remain intact for other operations
    DynamicArray arrCopy = sourceArr;

    SortPerformanceMetrics arrMetrics;

    mergeSortArray(arrCopy, criterion, order, facilityName, arrMetrics);

    if (showRecords) {
        displaySortedPatients(arrCopy, facilityName + " (" + getCriterionLabel(criterion) + ")", recordLimit);
    }

    displaySortingComparisonTable(arrMetrics);
}

#endif
