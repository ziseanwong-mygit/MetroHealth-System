#ifndef QUICK_SORT_LL_HPP
#define QUICK_SORT_LL_HPP

#include "SortUtilsLL.hpp"

// ---------------------------Quick Sort Algorithm (Singly Linked List)---------------------------

// Internal partition function for singly linked list.
inline Node* partitionLinkedList(
    Node* head, Node* end, SortCriterion criterion, SortOrder order, long long& comparisons, long long& swaps
) {
    Patient pivot = end->data;

    Node* writePtr = head;
    Node* scan = head;

    while (scan != nullptr) {
        comparisons++;
        if (comesBefore(scan->data, pivot, criterion, order)) {
            if (writePtr != scan) {
                Patient t = writePtr->data;
                writePtr->data = scan->data;
                scan->data = t;
                swaps++;
            }
            writePtr = writePtr->next;
        }
        if (scan == end) break;
        scan = scan->next;
    }

    if (writePtr != end) {
        Patient t = writePtr->data;
        writePtr->data = end->data;
        end->data = t;
        swaps++;
    }

    return writePtr;
}

// The main process to sort singly linked list using quick sort
inline void quickSortLinkedListHelper(
    Node* head, Node* end, SortCriterion criterion, SortOrder order, long long& comparisons, long long& swaps
) {
    if (head == nullptr || head == end) return;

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
    SinglyLinkedList& list, SortCriterion criterion, SortOrder order, const string& datasetName, SortPerformanceMetrics& metrics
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

#endif
