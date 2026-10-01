#ifndef QUICK_SORT_HPP
#define QUICK_SORT_HPP

// Quick sort algorithm for dynamic array and singly linked list

#include "SortUtils.hpp"

// ---------------------------Quick Sort Algorithm (Dynamic Array)---------------------------

// Internal partition function for dynamic array; return the final sorted index of the pivot
inline int partitionArray(
    DynamicArray& arr,
    int low,
    int high,
    SortCriterion criterion,
    SortOrder order,
    long long& comparisons,
    long long& swaps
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
    DynamicArray& arr,
    int low,
    int high,
    SortCriterion criterion,
    SortOrder order,
    long long& comparisons,
    long long& swaps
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

// ---------------------------Quick Sort Algorithm (Singly Linked List)---------------------------

// Internal partition function for singly linked list.
// Uses a Lomuto-style single-pass approach (same logic as the array version):
//   - 'pivot' is the data in the 'end' node.
//   - 'writePtr' tracks the boundary of the "smaller-than-pivot" region.
//   - Every node from 'head' to 'end' (inclusive) is visited once:
//       If its data comes before the pivot, swap its data with writePtr's data
//       and advance writePtr.
//   - After the scan, swap pivot data into writePtr — that is the pivot's
//     final sorted position.
// Returns a pointer to the node now holding the pivot.
//
// FIX: The old two-phase counting approach only rearranged the left partition
// in one pass and left the right side (pivotLandingNode->next .. end) completely
// unpartitioned, causing recursive calls to receive dirty sub-ranges and produce
// incorrect results. This single-pass version correctly partitions the full range.
inline Node* partitionLinkedList(
    Node* head,
    Node* end,
    SortCriterion criterion,
    SortOrder order,
    long long& comparisons,
    long long& swaps
) {
    Patient pivot = end->data; // Pivot is always the data in the last node of the range

    Node* writePtr = head;     // writePtr points to where the next "smaller" element goes
    Node* scan = head;         // scan walks every node from head to end (inclusive)

    // Visit every node from head up to and including end
    while (scan != nullptr) {
        comparisons++;
        if (comesBefore(scan->data, pivot, criterion, order)) {
            // This element belongs on the left side of the pivot — swap it into place
            if (writePtr != scan) {
                Patient t = writePtr->data;
                writePtr->data = scan->data;
                scan->data = t;
                swaps++;
            }
            writePtr = writePtr->next; // Advance the boundary
        }
        if (scan == end) break; // Processed the end node; stop
        scan = scan->next;
    }

    // Place the pivot at the writePtr position (its correct sorted position)
    if (writePtr != end) {
        Patient t = writePtr->data;
        writePtr->data = end->data;
        end->data = t;
        swaps++;
    }

    return writePtr; // writePtr now holds the pivot in its final sorted position
}

// The main process to sort singly linked list using quick sort
inline void quickSortLinkedListHelper(
    Node* head,
    Node* end,
    SortCriterion criterion,
    SortOrder order,
    long long& comparisons,
    long long& swaps
) {
    if (head == nullptr || head == end) return;

    // Partition and get the pivot node
    Node* pivot = partitionLinkedList(head, end, criterion, order, comparisons, swaps);

    // Recursively sort the left part (nodes before the pivot)
    if (pivot != head) {
        Node* prev = head;
        while (prev->next != pivot) {
            prev = prev->next;
        }
        quickSortLinkedListHelper(head, prev, criterion, order, comparisons, swaps);
    }

    // Recursively sort the right part (nodes after the pivot)
    if (pivot->next != nullptr && pivot->next != end->next) {
        quickSortLinkedListHelper(pivot->next, end, criterion, order, comparisons, swaps);
    }
}

// Recursively sort left or right partitions of the singly linked list
inline void quickSortLinkedList(
    SinglyLinkedList& list,
    SortCriterion criterion,
    SortOrder order,
    const string& datasetName,
    SortPerformanceMetrics& metrics
) {
    int n = list.getSize();

    metrics.algorithmName = "Quick Sort (Singly Linked List)";
    metrics.datasetName = datasetName;
    metrics.criterionName = getCriterionLabel(criterion);
    metrics.orderName = getOrderLabel(order);
    metrics.recordCount = n;
    metrics.comparisons = 0;
    metrics.swaps = 0;
    metrics.pointerOverheadBytes = (size_t)n * sizeof(Node*);
    // Memory footprint = sizeof(SinglyLinkedList) + n * sizeof(Node)
    metrics.memoryFootprintBytes = sizeof(SinglyLinkedList) + (size_t)n * sizeof(Node);

    // Complexity specifications
    metrics.timeComplexityBest = "O(N log N) - Log-Linear";
    metrics.timeComplexityAvg = "O(N log N) - Log-Linear";
    metrics.timeComplexityWorst = "O(N^2) - Quadratic (Unbalanced)";
    metrics.spaceComplexity = "O(log N) - Call Stack";
    metrics.accessComplexity = "O(N) Sequential Traversal";

    if (n <= 1 || list.getHead() == nullptr) {
        metrics.exeTimeMicroseconds = 0.0;
        metrics.exeTimeMilliseconds = 0.0;
        return;
    }

    // Find the tail node (needed as the 'end' pointer for the recursive helper)
    Node* tail = list.getHead();
    while (tail->next != nullptr) {
        tail = tail->next;
    }

    auto startTime = chrono::high_resolution_clock::now();

    quickSortLinkedListHelper(list.getHead(), tail, criterion, order, metrics.comparisons, metrics.swaps);

    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> elapsedMicros = endTime - startTime;
    metrics.exeTimeMicroseconds = elapsedMicros.count();
    metrics.exeTimeMilliseconds = metrics.exeTimeMicroseconds / 1000.0;
}

// Function used by main.cpp to begin the sorting process and display results.
inline void runQuickSortExperiment(
    const DynamicArray& sourceArr,
    const SinglyLinkedList& sourceLL,
    const string& facilityName,
    SortCriterion criterion,
    SortOrder order = ASCENDING,
    bool showRecords = true,
    int recordLimit = 15
) {
    // Deep copies so original datasets remain intact for other operations
    DynamicArray arrCopy = sourceArr;
    SinglyLinkedList llCopy = sourceLL;

    SortPerformanceMetrics arrMetrics;
    SortPerformanceMetrics llMetrics;

    quickSortArray(arrCopy, criterion, order, facilityName, arrMetrics);
    quickSortLinkedList(llCopy, criterion, order, facilityName, llMetrics);

    if (showRecords) {
        displaySortedPatients(arrCopy, facilityName + " (" + getCriterionLabel(criterion) + ")", recordLimit);
		displaySortedPatientsLL(llCopy, facilityName + " (" + getCriterionLabel(criterion) + ")", recordLimit);
    }

    displaySortingComparisonTable(arrMetrics, llMetrics);
}

#endif
