#ifndef QUICK_SORT_HPP
#define QUICK_SORT_HPP

#include "SortUtils.hpp"

inline Node* partitionLinkedList(
    Node* head,
    Node* end,
    SortCriterion criterion,
    SortOrder order,
    long long& comparisons,
    long long& swaps
) {
    Patient pivot = end->data;
    Node* writePointer = head;
    Node* scan = head;

    while (scan != nullptr) {
        if (scan == end) break;
        comparisons++;
        if (comesBefore(scan->data, pivot, criterion, order)) {
            if (writePointer != scan) {
                Patient temp = writePointer->data;
                writePointer->data = scan->data;
                scan->data = temp;
                swaps++;
            }
            writePointer = writePointer->next;
        }
        scan = scan->next;
    }

    if (writePointer != end) {
        Patient temp = writePointer->data;
        writePointer->data = end->data;
        end->data = temp;
        swaps++;
    }
    return writePointer;
}

inline void quickSortLinkedListHelper(
    Node* head,
    Node* end,
    SortCriterion criterion,
    SortOrder order,
    long long& comparisons,
    long long& swaps
) {
    if (head == nullptr || end == nullptr || head == end) return;
    Node* pivot = partitionLinkedList(head, end, criterion, order, comparisons, swaps);

    if (pivot != head) {
        Node* previous = head;
        while (previous != nullptr && previous->next != pivot) previous = previous->next;
        if (previous != nullptr) quickSortLinkedListHelper(head, previous, criterion, order, comparisons, swaps);
    }
    if (pivot != nullptr && pivot->next != nullptr) {
        quickSortLinkedListHelper(pivot->next, end, criterion, order, comparisons, swaps);
    }
}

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
    metrics.pointerOverheadBytes = static_cast<size_t>(n) * sizeof(Node*);
    metrics.memoryFootprintBytes = sizeof(SinglyLinkedList) + static_cast<size_t>(n) * sizeof(Node);
    metrics.timeComplexityBest = "O(N log N) - Log-Linear";
    metrics.timeComplexityAvg = "O(N log N) - Log-Linear";
    metrics.timeComplexityWorst = "O(N^2) - Unbalanced Pivot";
    metrics.spaceComplexity = "O(log N) Average Recursion Stack";
    metrics.accessComplexity = "O(N) Sequential Pointer Traversal";

    if (n <= 1 || list.getHead() == nullptr) return;

    Node* tail = list.getHead();
    while (tail->next != nullptr) tail = tail->next;

    auto startTime = chrono::high_resolution_clock::now();
    quickSortLinkedListHelper(list.getHead(), tail, criterion, order, metrics.comparisons, metrics.swaps);
    auto endTime = chrono::high_resolution_clock::now();

    chrono::duration<double, micro> elapsed = endTime - startTime;
    metrics.exeTimeMicroseconds = elapsed.count();
    metrics.exeTimeMilliseconds = metrics.exeTimeMicroseconds / 1000.0;
}

inline void runQuickSortExperiment(
    const SinglyLinkedList& sourceList,
    const string& facilityName,
    SortCriterion criterion,
    SortOrder order = ASCENDING,
    bool showRecords = true,
    int recordLimit = 15
) {
    SinglyLinkedList copy = sourceList;
    SortPerformanceMetrics metrics;
    quickSortLinkedList(copy, criterion, order, facilityName, metrics);
    if (showRecords) displaySortedPatients(copy, facilityName + " (" + getCriterionLabel(criterion) + ")", recordLimit);
    displaySortingPerformance(metrics);
}

#endif
