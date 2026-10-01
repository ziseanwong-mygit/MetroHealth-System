#ifndef BUBBLE_SORT_HPP
#define BUBBLE_SORT_HPP

// Bubble sort algorithm for dynamic array and singly linked list

#include "SortUtils.hpp"

// ---------------------------Bubble Sort Algorithm (Dynamic Array)---------------------------

inline void bubbleSortArray(
    DynamicArray& arr,
    SortCriterion criterion,
    SortOrder order,
    const string& datasetName,
    SortPerformanceMetrics& metrics
) {
    int n = arr.getSize();

	// Initialize metrics for bubble sort dynamic array
    metrics.algorithmName = "Bubble Sort (Dynamic Array)";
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
    metrics.timeComplexityBest  = "O(N) - Linear (Early Break)";
    metrics.timeComplexityAvg   = "O(N^2) - Quadratic";
    metrics.timeComplexityWorst = "O(N^2) - Quadratic (Reversed)";
    metrics.spaceComplexity    = "O(1) - In-place Array";
    metrics.accessComplexity   = "O(1) Direct Indexing [j]";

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

// ---------------------------Bubble Sort Algorithm (Singly Linked List)---------------------------

inline void bubbleSortLinkedList(
    SinglyLinkedList& list,
    SortCriterion criterion,
    SortOrder order,
    const string& datasetName,
    SortPerformanceMetrics& metrics
) {
    int n = list.getSize();

    // Initialize metrics for bubble sort singly linked list
    metrics.algorithmName = "Bubble Sort (Singly Linked List)";
    metrics.datasetName = datasetName;
    metrics.criterionName = getCriterionLabel(criterion);
    metrics.orderName = getOrderLabel(order);
    metrics.recordCount = n;
    metrics.comparisons = 0;
    metrics.swaps = 0;
    // Each node contains a next pointer -- sizeof(Node*) = 8 bytes on 64-bit systems
    metrics.pointerOverheadBytes = (size_t)n * sizeof(Node*);
    // Memory footprint = sizeof(SinglyLinkedList) + n * sizeof(Node)
    metrics.memoryFootprintBytes = sizeof(SinglyLinkedList) + (size_t)n * sizeof(Node);

    // Complexity specifications
    metrics.timeComplexityBest  = "O(N) - Linear (Early Break)";
    metrics.timeComplexityAvg   = "O(N^2) - Quadratic";
    metrics.timeComplexityWorst = "O(N^2) - Quadratic (Reversed)";
    metrics.spaceComplexity    = "O(1) - In-place Node Swap";
    metrics.accessComplexity   = "O(1) Sequential next Pointer";

	// Edge case: If the list has 0 or 1 element, it's already sorted
    if (n <= 1 || list.getHead() == nullptr) {
        metrics.exeTimeMicroseconds = 0.0;
        metrics.exeTimeMilliseconds = 0.0;
        return;
    }

    auto startTime = chrono::high_resolution_clock::now();

    Node* endMarker = nullptr;
    bool swapped = true;

    while (swapped) {
        swapped = false;
        Node* curr = list.getHead();

        while (curr != nullptr && curr->next != endMarker) {
            metrics.comparisons++;
            if (shouldSwapPatients(curr->data, curr->next->data, criterion, order)) {
                // In-place node data swap
                Patient temp = curr->data;
                curr->data = curr->next->data;
                curr->next->data = temp;

                metrics.swaps++;
                swapped = true;
            }
            curr = curr->next;
        }
        // After each complete pass, the largest unsorted element has bubbled to curr
        endMarker = curr;
    }

    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> elapsedMicros = endTime - startTime;
    metrics.exeTimeMicroseconds = elapsedMicros.count();
    metrics.exeTimeMilliseconds = metrics.exeTimeMicroseconds / 1000.0;
}

// Function used by main.cpp to begin the sorting process and display results.
inline void runSortingExperiment(
    const DynamicArray& sourceArr,
    const SinglyLinkedList& sourceLL,
    const string& facilityName,
    SortCriterion criterion,
    SortOrder order = ASCENDING,
    bool showRecords = true,
    int recordLimit = 15
) {
    // Work on deep copies so the original datasets remain intact for other operations
    DynamicArray arrCopy = sourceArr;
    SinglyLinkedList llCopy = sourceLL;

    SortPerformanceMetrics arrMetrics;
    SortPerformanceMetrics llMetrics;

    bubbleSortArray(arrCopy, criterion, order, facilityName, arrMetrics);
    bubbleSortLinkedList(llCopy, criterion, order, facilityName, llMetrics);

    if (showRecords) {
        displaySortedPatients(arrCopy, facilityName + " (" + getCriterionLabel(criterion) + ")", recordLimit);
        displaySortedPatientsLL(llCopy, facilityName + " (" + getCriterionLabel(criterion) + ")", recordLimit);
    }

    displaySortingComparisonTable(arrMetrics, llMetrics);
}

#endif
