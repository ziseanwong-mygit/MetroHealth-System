#ifndef MERGE_SORT_HPP
#define MERGE_SORT_HPP

// Merge sort algorithm for dynamic array and singly linked list

#include "SortUtils.hpp"

// ---------------------------Merge Sort Algorithm (Dynamic Array)---------------------------

// Internal merge step for dynamic array
inline void mergeArray(
    DynamicArray& arr,
    int low,
    int mid,
    int high,
    SortCriterion criterion,
    SortOrder order,
    long long& comparisons,
    long long& swaps
) {

    // Number of elements in left half and right half
    int leftSize  = mid - low + 1;
    int rightSize = high - mid;

    // Allocate temporary buffers to hold copies of each half
    Patient* leftBuf  = new Patient[leftSize];
    Patient* rightBuf = new Patient[rightSize];

    // Copy data into temporary buffers
    for (int i = 0; i < leftSize;  i++) leftBuf[i]  = arr[low + i];
    for (int j = 0; j < rightSize; j++) rightBuf[j] = arr[mid + 1 + j];

    int i = 0; // Pointer into leftBuf
    int j = 0; // Pointer into rightBuf
    int k = low; // Pointer into arr (write position)

    // Merge: pick the smaller front element from each half and write it back
    while (i < leftSize && j < rightSize) {
        comparisons++;
        if (comesBefore(leftBuf[i], rightBuf[j], criterion, order)) {
            arr[k] = leftBuf[i];
            i++;
        } else {
            arr[k] = rightBuf[j];
            j++;
            swaps++; // Count a displacement as a "swap" for metrics consistency
        }
        k++;
    }

    // Copy any remaining elements from the left buffer
    while (i < leftSize) {
        arr[k] = leftBuf[i];
        i++; k++;
    }

    // Copy any remaining elements from the right buffer
    while (j < rightSize) {
        arr[k] = rightBuf[j];
        j++; k++;
    }

    delete[] leftBuf;
    delete[] rightBuf;
}

// The main process to sort dynamic array using merge sort
inline void mergeSortArrayHelper(
    DynamicArray& arr,
    int low,
    int high,
    SortCriterion criterion,
    SortOrder order,
    long long& comparisons,
    long long& swaps
) {
    if (low >= high) return; // Base case: a single element is already sorted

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
    DynamicArray& arr,
    SortCriterion criterion,
    SortOrder order,
    const string& datasetName,
    SortPerformanceMetrics& metrics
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

    // Complexity Specifications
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

// ---------------------------Merge Sort Algorithm (Singly Linked List)---------------------------

// Internal helper: Find the middle node using slow/fast pointer technique
// Return the node just before the midpoint so can split cleanly
inline Node* getMiddleNode(Node* head) {
    if (head == nullptr) return nullptr;
    Node* slow = head;
    Node* fast = head->next; // Fast starts one ahead so slow stops at left-mid
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow; // slow is now at the midpoint (left half ends here)
}

// Internal merge step for singly linked list; return the head of the merged list
inline Node* mergeLinkedLists(
    Node* left,
    Node* right,
    SortCriterion criterion,
    SortOrder order,
    long long& comparisons,
    long long& swaps
) {
    // Use a dummy sentinel node to simplify the head-attachment logic
    Patient dummyPatient;
    Node dummy(dummyPatient);
    Node* tail = &dummy;

    while (left != nullptr && right != nullptr) {
        comparisons++;
        if (comesBefore(left->data, right->data, criterion, order)) {
            tail->next = left;
            left = left->next;
        } 
        else {
            tail->next = right;
            right = right->next;
            swaps++; // Count a right-side pick as a displacement for metrics
        }
        tail = tail->next;
    }

    // Attach any remaining nodes from whichever half is not yet exhausted
    tail->next = (left != nullptr) ? left : right;

    return dummy.next; // Return actual merged head (skip the dummy)
}

// The main process to sort singly linked list using merge sort; returns the new head of the sorted list
inline Node* mergeSortLinkedListHelper(
    Node* head,
    SortCriterion criterion,
    SortOrder order,
    long long& comparisons,
    long long& swaps
) {
    // Base case: 0 or 1 node is already sorted
    if (head == nullptr || head->next == nullptr) return head;

    // Find the midpoint and split the list into two halves
    Node* mid = getMiddleNode(head);
    Node* rightHead = mid->next;
    mid->next = nullptr; // Cut the link — left half ends at 'mid'

    // Recursively sort each half
    Node* sortedLeft  = mergeSortLinkedListHelper(head, criterion, order, comparisons, swaps);
    Node* sortedRight = mergeSortLinkedListHelper(rightHead, criterion, order, comparisons, swaps);

    // Merge the two sorted halves
    return mergeLinkedLists(sortedLeft, sortedRight, criterion, order, comparisons, swaps);
}

// Recursively sort left or right partitions of the singly linked list
inline void mergeSortLinkedList(
    SinglyLinkedList& list,
    SortCriterion criterion,
    SortOrder order,
    const string& datasetName,
    SortPerformanceMetrics& metrics
) {
    int n = list.getSize();

    metrics.algorithmName = "Merge Sort (Singly Linked List)";
    metrics.datasetName = datasetName;
    metrics.criterionName = getCriterionLabel(criterion);
    metrics.orderName = getOrderLabel(order);
    metrics.recordCount = n;
    metrics.comparisons = 0;
    metrics.swaps = 0;
    metrics.pointerOverheadBytes = (size_t)n * sizeof(Node*);
    // Merge sort on a linked list needs no extra buffer — only the call stack
    metrics.memoryFootprintBytes = sizeof(SinglyLinkedList) + (size_t)n * sizeof(Node);

    // Complexity specifications
    metrics.timeComplexityBest = "O(N log N) - Log-Linear";
    metrics.timeComplexityAvg = "O(N log N) - Log-Linear";
    metrics.timeComplexityWorst = "O(N log N) - Guaranteed";
    metrics.spaceComplexity = "O(log N) - Recursion Stack";
    metrics.accessComplexity = "O(N) Pointer Mid Search";

    if (n <= 1 || list.getHead() == nullptr) {
        metrics.exeTimeMicroseconds = 0.0;
        metrics.exeTimeMilliseconds = 0.0;
        return;
    }

    auto startTime = chrono::high_resolution_clock::now();

    // Sort and get back the new head
    Node* sortedHead = mergeSortLinkedListHelper(
        list.getHead(), criterion, order, metrics.comparisons, metrics.swaps
    );

    // Update the list's internal head pointer to the new sorted head
    list.setHead(sortedHead);

    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> elapsedMicros = endTime - startTime;
    metrics.exeTimeMicroseconds = elapsedMicros.count();
    metrics.exeTimeMilliseconds = metrics.exeTimeMicroseconds / 1000.0;
}

// Function used by main.cpp to begin the sorting process and display results.
inline void runMergeSortExperiment(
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

    mergeSortArray(arrCopy, criterion, order, facilityName, arrMetrics);
    mergeSortLinkedList(llCopy, criterion, order, facilityName, llMetrics);

    if (showRecords) {
        displaySortedPatients(arrCopy, facilityName + " (" + getCriterionLabel(criterion) + ")", recordLimit);
		displaySortedPatientsLL(llCopy, facilityName + " (" + getCriterionLabel(criterion) + ")", recordLimit);
    }

    displaySortingComparisonTable(arrMetrics, llMetrics);
}

#endif
